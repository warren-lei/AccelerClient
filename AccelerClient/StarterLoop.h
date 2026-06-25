#pragma once

#include "base/basictypes.h"
#include "base/memory/ref_counted.h"
#include "base/memory/scoped_ptr.h"
#include "notification/notification_service_impl.h"
#include "threads/ThreadsManager.h"
#include "threads/ThreadsImpl.h"

class CommandLine;

// Implements the main browser loop stages called from BrowserMainRunner.
// See comments in browser_main_parts.h for additional info.
class  StarterLoop 
{
public:
	class Delegate
	{
	public:
		// 需要很早就做的操作
		virtual void EarlyInitialization() = 0;
		// 创建线程之前需要做的事情
		virtual void PreCreateThreads() = 0;
		// 线程池已经创建
		virtual void ThreadsStarted() = 0;
		// 表示将要开启消息循环
		virtual void PreMainMessageLoopRun() = 0;
		virtual void MainMessageLoopQuit() = 0;
		// 表示将要结束线程池
		virtual void ThreadsWillEnd() = 0;
		virtual void ProcessWillEixt() = 0;
	};

public:
	// Returns the current instance. This is used to get access to the getters
	// that return objects which are owned by this class.
	static StarterLoop* GetInstance();

	explicit StarterLoop(Delegate* delegate);
	virtual ~StarterLoop();

	void Init();
	void EarlyInitialization();

	// Create and start running the tasks we need to complete startup. Note that
	// this can be called more than once (currently only on Android) if we get a
	// request for synchronous startup while the tasks created by asynchronous
	// startup are still running.
	void CreateStartupTasks();

	// Perform the default message loop run logic.
	void RunMainMessageLoop();

	// Performs the shutdown sequence, starting with PostMainMessageLoopRun
	// through stopping threads to PostDestroyThreads.
	void ShutdownThreadsAndCleanUp();

	int GetResultCode() const { return result_code_; }

	void SetMessagePumpDispatcher(MessageLoop::Dispatcher* dispatcher);

private:

	void InitializeMainThread();

	// Called just before creating the threads
	void PreCreateThreads();

	// Create all secondary threads.
	int CreateThreads();

	// Called right after the browser threads have been started.
	void ThreadsStarted();

	void ThreadsWillEnd();

	int PreMainMessageLoopRun();

	void MainMessageLoopRun();

	int result_code_;
	// True if the non-UI threads were created.
	bool created_threads_;

	scoped_ptr<NotificationServiceImpl> notification_service_;

	// Members initialized in |MainMessageLoopStart()| ---------------------------
	scoped_ptr<MessageLoop> main_message_loop_;

	// Members initialized in |InitializeMainThread()| ---------------------------
	// This must get destroyed before other threads that are created in parts_.
	scoped_ptr<ThreadImpl> main_thread_;

	// Members initialized in |RunMainMessageLoopParts()| ------------------------
	scoped_ptr<ThreadImpl> file_thread_;
	scoped_ptr<ThreadImpl> io_thread_;

	scoped_ptr<ThreadImpl> download_thread_;
	MessageLoop::Dispatcher* message_pump_dispatcher_;
	Delegate*          delegate_;

	bool is_tracing_startup_;

	DISALLOW_COPY_AND_ASSIGN(StarterLoop);
};
