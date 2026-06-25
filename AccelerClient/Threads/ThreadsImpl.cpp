#include "stdafx.h"
#include "ThreadsManager.h"
#include "ThreadsImpl.h"
#include <string>
#include "base/bind.h"
#include "base/lazy_instance.h"
#include "base/threading/thread_restrictions.h"
#include "base/threading/thread.h"

namespace {

	// Friendly names for the well-known threads.
	static const char* g_browser_thread_names[ThreadsManager::ID_COUNT] = {
		"UIThread",
		"FileThread",
		"IOThread",
		"DownloadThread"
	};

	struct ThreadGlobals {
		ThreadGlobals()
			: blocking_pool(new base::SequencedWorkerPool(3, "BlockingPool")) {
			memset(threads, 0, ThreadsManager::ID_COUNT * sizeof(threads[0]));
		}

		// This lock protects |threads|. Do not read or modify that array
		// without holding this lock. Do not block while holding this lock.
		base::Lock lock;

		// This array is protected by |lock|. The threads are not owned by this
		// array. Typically, the threads are owned on the UI thread by
		// BrowserMainLoop. ThreadImpl objects remove themselves from this
		// array upon destruction.
		ThreadImpl* threads[ThreadsManager::ID_COUNT];

		const scoped_refptr<base::SequencedWorkerPool> blocking_pool;
	};

	base::LazyInstance<ThreadGlobals>::Leaky
		g_globals = LAZY_INSTANCE_INITIALIZER;

}  // namespace

ThreadImpl::ThreadImpl(ID identifier)
	: Thread(g_browser_thread_names[identifier]),
	identifier_(identifier) {
	Initialize();
}

ThreadImpl::ThreadImpl(ThreadsManager::ID identifier,
	MessageLoop* message_loop)
	: Thread(message_loop->thread_name().c_str()), identifier_(identifier) {
	set_message_loop(message_loop);
	Initialize();
}

// static
void ThreadImpl::ShutdownThreadPool() {
	// The goal is to make it impossible for chrome to 'infinite loop' during
	// shutdown, but to reasonably expect that all BLOCKING_SHUTDOWN tasks queued
	// during shutdown get run. There's nothing particularly scientific about the
	// number chosen.
	ThreadGlobals& globals = g_globals.Get();
	globals.blocking_pool->Shutdown();
}

// static
void ThreadImpl::FlushThreadPoolHelper() {
	// We don't want to create a pool if none exists.
	if (g_globals == NULL)
		return;
	g_globals.Get().blocking_pool->FlushForTesting();
}

// We disable optimizations for this block of functions so the compiler doesn't
// merge them all together.
MSVC_DISABLE_OPTIMIZE()
MSVC_PUSH_DISABLE_WARNING(4748)

NOINLINE void ThreadImpl::UIThreadRun(MessageLoop* message_loop) {
	volatile int line_number = __LINE__;
	Thread::Run(message_loop);
	CHECK_GT(line_number, 0);
}


NOINLINE void ThreadImpl::FileThreadRun(
	MessageLoop* message_loop) {
	volatile int line_number = __LINE__;
	Thread::Run(message_loop);
	CHECK_GT(line_number, 0);
}

NOINLINE void ThreadImpl::IOThreadRun(MessageLoop* message_loop) {
	volatile int line_number = __LINE__;
	Thread::Run(message_loop);
	CHECK_GT(line_number, 0);
}

MSVC_POP_WARNING()
MSVC_ENABLE_OPTIMIZE();

void ThreadImpl::Init() {

}

void ThreadImpl::Run(MessageLoop* message_loop) {
	ThreadsManager::ID thread_id = ID_COUNT;
	if (!GetCurrentThreadIdentifier(&thread_id))
		return Thread::Run(message_loop);

	switch (thread_id) {
	case ThreadsManager::UI:
		return UIThreadRun(message_loop);
	case ThreadsManager::FILE:
		return FileThreadRun(message_loop);
	case ThreadsManager::IO:
		return IOThreadRun(message_loop);
	case ThreadsManager::ID_COUNT:
		CHECK(false);  // This shouldn't actually be reached!
		break;
	}
	Thread::Run(message_loop);
}

void ThreadImpl::CleanUp() {
	ThreadGlobals& globals = g_globals.Get();
}

void ThreadImpl::Initialize() {
	ThreadGlobals& globals = g_globals.Get();

	base::AutoLock lock(globals.lock);
	DCHECK(identifier_ >= 0 && identifier_ < ID_COUNT);
	DCHECK(globals.threads[identifier_] == NULL);
	globals.threads[identifier_] = this;
}

ThreadImpl::~ThreadImpl() {
	// All Thread subclasses must call Stop() in the destructor. This is
	// doubly important here as various bits of code check they are on
	// the right ThreadsManager.
	Stop();

	ThreadGlobals& globals = g_globals.Get();
	base::AutoLock lock(globals.lock);
	globals.threads[identifier_] = NULL;
#ifndef NDEBUG
	// Double check that the threads are ordered correctly in the enumeration.
	for (int i = identifier_ + 1; i < ID_COUNT; ++i) {
		DCHECK(!globals.threads[i]) <<
			"Threads must be listed in the reverse order that they die";
	}
#endif
}

// static
bool ThreadImpl::PostTaskHelper(ThreadsManager::ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	base::TimeDelta delay,
	bool nestable) {
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	// Optimization: to avoid unnecessary locks, we listed the ID enumeration in
	// order of lifetime.  So no need to lock if we know that the target thread
	// outlives current thread.
	// Note: since the array is so small, ok to loop instead of creating a map,
	// which would require a lock because std::map isn't thread safe, defeating
	// the whole purpose of this optimization.
	ThreadsManager::ID current_thread = ID_COUNT;
	bool target_thread_outlives_current =
		GetCurrentThreadIdentifier(&current_thread) &&
		current_thread >= identifier;

	ThreadGlobals& globals = g_globals.Get();
	if (!target_thread_outlives_current)
		globals.lock.Acquire();

	MessageLoop* message_loop =
		globals.threads[identifier] ? globals.threads[identifier]->message_loop()
		: NULL;
	if (message_loop) {
		if (nestable) {
			message_loop->PostDelayedTask(from_here, task, delay);
		}
		else {
			message_loop->PostNonNestableDelayedTask(from_here, task, delay);
		}
	}

	if (!target_thread_outlives_current)
		globals.lock.Release();

	return !!message_loop;
}

// An implementation of MessageLoopProxy to be used in conjunction
// with ThreadsManager.
class ThreadMessageLoopProxy : public base::MessageLoopProxy {
public:
	explicit ThreadMessageLoopProxy(ThreadsManager::ID identifier)
		: id_(identifier) {
	}

	// MessageLoopProxy implementation.
	virtual bool PostDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task, base::TimeDelta delay) OVERRIDE {
		return ThreadsManager::PostDelayedTask(id_, from_here, task, delay);
	}

	virtual bool PostNonNestableDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::TimeDelta delay) OVERRIDE {
		return ThreadsManager::PostNonNestableDelayedTask(id_, from_here, task, delay);
	}

	virtual bool PostNonNestableDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		int64 delay_ms) OVERRIDE {
		return ThreadsManager::PostNonNestableDelayedTask(id_, from_here, task, base::TimeDelta::FromMilliseconds(delay_ms));
	}

	virtual bool RunsTasksOnCurrentThread() const OVERRIDE {
		return ThreadsManager::CurrentlyOn(id_);
	}

	virtual bool PostDelayedTask(const tracked_objects::Location& from_here,
		const base::Closure& task,
		int64 delay_ms) OVERRIDE {
		return ThreadsManager::PostDelayedTask(id_, from_here, task, base::TimeDelta::FromMilliseconds(delay_ms));
	}
protected:
	virtual ~ThreadMessageLoopProxy() {}

private:
	ThreadsManager::ID id_;
	DISALLOW_COPY_AND_ASSIGN(ThreadMessageLoopProxy);
};

// static
bool ThreadsManager::PostBlockingPoolTask(
	const tracked_objects::Location& from_here,
	const base::Closure& task) {
	return g_globals.Get().blocking_pool->PostWorkerTask(from_here, task);
}

// static
bool ThreadsManager::PostBlockingPoolTaskAndReply(
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	const base::Closure& reply) {
	return g_globals.Get().blocking_pool->PostTaskAndReply(
		from_here, task, reply);
}

// static
bool ThreadsManager::PostBlockingPoolSequencedTask(
	const std::string& sequence_token_name,
	const tracked_objects::Location& from_here,
	const base::Closure& task) {
	return g_globals.Get().blocking_pool->PostNamedSequencedWorkerTask(
		sequence_token_name, from_here, task);
}

// static
bool ThreadsManager::PostPoolTaskWithShutdownBehavior(
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	base::SequencedWorkerPool::WorkerShutdown shutdown_behavior) {
	return g_globals.Get().blocking_pool->PostWorkerTaskWithShutdownBehavior(
		from_here, task, shutdown_behavior);
}

// static
base::SequencedWorkerPool* ThreadsManager::GetBlockingPool() {
	return g_globals.Get().blocking_pool.get();
}

// static
bool ThreadsManager::IsThreadInitialized(ID identifier) {
	if (g_globals == NULL)
		return false;

	ThreadGlobals& globals = g_globals.Get();
	base::AutoLock lock(globals.lock);
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	return globals.threads[identifier] != NULL;
}

// static
bool ThreadsManager::CurrentlyOn(ID identifier) {
	// We shouldn't use MessageLoop::current() since it uses LazyInstance which
	// may be deleted by ~AtExitManager when a WorkerPool thread calls this
	// function.
	// http://crbug.com/63678
	base::ThreadRestrictions::ScopedAllowSingleton allow_singleton;
	ThreadGlobals& globals = g_globals.Get();
	base::AutoLock lock(globals.lock);
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	return globals.threads[identifier] &&
		globals.threads[identifier]->message_loop() ==
		MessageLoop::current();
}

// static
bool ThreadsManager::IsMessageLoopValid(ID identifier) {
	if (g_globals == NULL)
		return false;

	ThreadGlobals& globals = g_globals.Get();
	base::AutoLock lock(globals.lock);
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	return globals.threads[identifier] &&
		globals.threads[identifier]->message_loop();
}

// static
bool ThreadsManager::PostTask(ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task) {
	return ThreadImpl::PostTaskHelper(
		identifier, from_here, task, base::TimeDelta(), true);
}

// static
bool ThreadsManager::PostDelayedTask(ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	base::TimeDelta delay) {
	return ThreadImpl::PostTaskHelper(
		identifier, from_here, task, delay, true);
}

// static
bool ThreadsManager::PostNonNestableTask(
	ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task) {
	return ThreadImpl::PostTaskHelper(
		identifier, from_here, task, base::TimeDelta(), false);
}

// static
bool ThreadsManager::PostNonNestableDelayedTask(
	ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	base::TimeDelta delay) {
	return ThreadImpl::PostTaskHelper(
		identifier, from_here, task, delay, false);
}

// static
bool ThreadsManager::PostTaskAndReply(
	ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	const base::Closure& reply) {
	return GetMessageLoopProxyForThread(identifier)->PostTaskAndReply(from_here,
		task,
		reply);
}

// static
bool ThreadsManager::GetCurrentThreadIdentifier(ID* identifier) {
	if (g_globals == NULL)
		return false;

	// We shouldn't use MessageLoop::current() since it uses LazyInstance which
	// may be deleted by ~AtExitManager when a WorkerPool thread calls this
	// function.
	// http://crbug.com/63678
	base::ThreadRestrictions::ScopedAllowSingleton allow_singleton;
	MessageLoop* cur_message_loop = MessageLoop::current();
	ThreadGlobals& globals = g_globals.Get();
	for (int i = 0; i < ID_COUNT; ++i) {
		if (globals.threads[i] &&
			globals.threads[i]->message_loop() == cur_message_loop) {
			*identifier = globals.threads[i]->identifier_;
			return true;
		}
	}

	return false;
}

// static
scoped_refptr<base::MessageLoopProxy>
ThreadsManager::GetMessageLoopProxyForThread(ID identifier) {
	return make_scoped_refptr(new ThreadMessageLoopProxy(identifier));
}

// static
MessageLoop* ThreadsManager::UnsafeGetMessageLoopForThread(ID identifier) {
	if (g_globals == NULL)
		return NULL;

	ThreadGlobals& globals = g_globals.Get();
	base::AutoLock lock(globals.lock);
	base::Thread* thread = globals.threads[identifier];
	DCHECK(thread);
	MessageLoop* loop = thread->message_loop();
	return loop;
}