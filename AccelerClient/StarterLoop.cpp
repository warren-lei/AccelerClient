// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
#include "stdafx.h"
#include "base/bind.h"
#include "base/message_loop.h"
#include "base/threading/thread_restrictions.h"
#include "StarterLoop.h"

// The currently-running StarterLoop.  There can be one or zero.
StarterLoop* g_current_mcbox_main_loop = NULL;


// StarterLoop construction / destruction =============================

StarterLoop* StarterLoop::GetInstance()
{
	assert(ThreadsManager::CurrentlyOn(ThreadsManager::UI));
	return g_current_mcbox_main_loop;
}

StarterLoop::StarterLoop(Delegate* delegate)
	: result_code_(0)
	, created_threads_(false)
	, delegate_(delegate)
	, message_pump_dispatcher_(NULL)
{
	DCHECK(!g_current_mcbox_main_loop);
	g_current_mcbox_main_loop = this;
}

StarterLoop::~StarterLoop()
{
	g_current_mcbox_main_loop = NULL;
}

void StarterLoop::Init()
{
}

void StarterLoop::EarlyInitialization()
{
	if (delegate_)
		delegate_->EarlyInitialization();
}

void StarterLoop::PreCreateThreads()
{
	if (delegate_)
		delegate_->PreCreateThreads();
}

int StarterLoop::CreateThreads()
{

	base::Thread::Options default_options;
	base::Thread::Options io_message_loop_options;
	io_message_loop_options.message_loop_type = MessageLoop::TYPE_IO;
	base::Thread::Options ui_message_loop_options;
	ui_message_loop_options.message_loop_type = MessageLoop::TYPE_UI;

	for (size_t thread_id = ThreadsManager::UI + 1;
		thread_id < ThreadsManager::ID_COUNT;
		++thread_id)
	{
		scoped_ptr<ThreadImpl>* thread_to_start = NULL;
		base::Thread::Options* options = &default_options;

		switch (thread_id)
		{
			// 文件线程需要一个UI消息循环
		case ThreadsManager::FILE:
			thread_to_start = &file_thread_;
			options = &ui_message_loop_options;
			break;
			// IO 线程主要是完成端口等操作
		case ThreadsManager::IO:
			thread_to_start = &io_thread_;
			options = &io_message_loop_options;
			break;
		case ThreadsManager::DOWNLOAD:
			thread_to_start = &download_thread_;
			options = &io_message_loop_options;
			break;
			// UI 线程不在这里创建
		case ThreadsManager::UI:
		case ThreadsManager::ID_COUNT:
		default:
			assert(false);
			break;
		}

		ThreadsManager::ID id = static_cast<ThreadsManager::ID>(thread_id);

		if (thread_to_start)
		{
			(*thread_to_start).reset(new ThreadImpl(id));
			(*thread_to_start)->StartWithOptions(*options);
		}
		else
		{
			assert(false);
		}

	}

	created_threads_ = true;
	return result_code_;
}

void StarterLoop::ThreadsStarted()
{
	if (delegate_)
		delegate_->ThreadsStarted();
}

int StarterLoop::PreMainMessageLoopRun()
{
	// If the UI thread blocks, the whole UI is unresponsive.
	// Do not allow disk IO from the UI thread.
	base::ThreadRestrictions::SetIOAllowed(false);
	base::ThreadRestrictions::DisallowWaiting();
	if (delegate_)
		delegate_->PreMainMessageLoopRun();

	return result_code_;
}

void StarterLoop::RunMainMessageLoop()
{

	// 需要很早初始化的东西
	EarlyInitialization();
	// 初始化主线程
	InitializeMainThread();
	// 创建线程池之前要做的事情
	PreCreateThreads();
	// 创建线程池
	CreateThreads();
	// 线程池已经创建
	ThreadsStarted();
	// 消息循环之前需要做的事情
	PreMainMessageLoopRun();
	// 开始主消息循环
	MainMessageLoopRun();
	// 线程将要推出
	ThreadsWillEnd();
	// 做最后的清理工作
	ShutdownThreadsAndCleanUp();

	if (delegate_)
	{
		delegate_->ProcessWillEixt();
	}
}

void StarterLoop::ShutdownThreadsAndCleanUp()
{
	if (!created_threads_)
	{
		return;
	}

	base::ThreadRestrictions::SetIOAllowed(true);
	ThreadsManager::PostTask(
		ThreadsManager::IO, FROM_HERE,
		base::Bind(base::IgnoreResult(&base::ThreadRestrictions::SetIOAllowed),
			true));

	// Must be size_t so we can subtract from it.
	for (size_t thread_id = ThreadsManager::ID_COUNT - 1;
		thread_id >= (ThreadsManager::UI + 1);
		--thread_id)
	{
		switch (thread_id)
		{
		case ThreadsManager::FILE:
		{
			file_thread_.reset();
			break;
		}
		case ThreadsManager::IO:
		{
			io_thread_.reset();
			break;
		}
		case ThreadsManager::DOWNLOAD:
		{
			download_thread_.reset();
			break;
		}

		case ThreadsManager::UI:
		case ThreadsManager::ID_COUNT:
		default:
			assert(false);
			break;
		}
	}

	// 终止线程池
	ThreadImpl::ShutdownThreadPool();
}

void StarterLoop::SetMessagePumpDispatcher(MessageLoop::Dispatcher * dispatcher)
{
	message_pump_dispatcher_ = dispatcher;
}

void StarterLoop::InitializeMainThread()
{

	notification_service_.reset(new NotificationServiceImpl);

	if (!MessageLoop::current())
		main_message_loop_.reset(new MessageLoopForUI);

	const char* kThreadName = "VSuMainThread";
	base::PlatformThread::SetName(kThreadName);
	if (main_message_loop_)
		main_message_loop_->set_thread_name(kThreadName);

	main_thread_.reset(
		new ThreadImpl(ThreadsManager::UI, MessageLoop::current()));
}

void StarterLoop::MainMessageLoopRun()
{
	if (!main_message_loop_)
		return;

	static_cast<MessageLoopForUI*>(main_message_loop_.get())->RunWithDispatcher(message_pump_dispatcher_);

	if (delegate_)
		delegate_->MainMessageLoopQuit();
}

void StarterLoop::ThreadsWillEnd()
{
	if (delegate_)
		delegate_->ThreadsWillEnd();
}