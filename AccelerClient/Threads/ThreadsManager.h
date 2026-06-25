#pragma once


#include <string>
#include "base/basictypes.h"
#include "base/callback.h"
#include "base/location.h"
#include "base/message_loop_proxy.h"
#include "base/task_runner_util.h"
#include "base/time.h"
#include "base/threading/sequenced_worker_pool.h"
#include "base/message_loop.h"

//线程和线程池接口
class ThreadsManager
{
public:
	// 如果需要添加线程，在这里添加一个ID，放在,ID_COUNT之前，然后在MainLoop里面添加创建和销毁，其他保证编过即可
	enum ID 
	{
		// The main thread in the browser.
		UI,
		// This is the thread that interacts with the file system.
		FILE,
		// This is the thread that processes IPC and network messages.
		IO,
		DOWNLOAD,
		// This identifier does not represent a thread.  Instead it counts the
		// number of well-known threads.  Insert new well-known threads before this
		// identifier.
		ID_COUNT
	};

	// These are the same methods in message_loop.h, but are guaranteed to either
	// get posted to the MessageLoop if it's still alive, or be deleted otherwise.
	// They return true iff the thread existed and the task was posted.  Note that
	// even if the task is posted, there's no guarantee that it will run, since
	// the target thread may already have a Quit message in its queue.
	static bool PostTask(ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task);
	static bool PostDelayedTask(ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::TimeDelta delay);
	static bool PostNonNestableTask(ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task);
	static bool PostNonNestableDelayedTask(
		ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::TimeDelta delay);

	static bool PostTaskAndReply(
		ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		const base::Closure& reply);

	template <typename ReturnType, typename ReplyArgType>
	static bool PostTaskAndReplyWithResult(
		ID identifier,
		const tracked_objects::Location& from_here,
		const base::Callback<ReturnType(void)>& task,
		const base::Callback<void(ReplyArgType)>& reply) {
		scoped_refptr<base::MessageLoopProxy> message_loop_proxy =
			GetMessageLoopProxyForThread(identifier);
		return base::PostTaskAndReplyWithResult(
			message_loop_proxy.get(), from_here, task, reply);
	}

	template <class T>
	static bool DeleteSoon(ID identifier,
		const tracked_objects::Location& from_here,
		const T* object) {
		return GetMessageLoopProxyForThread(identifier)->DeleteSoon(
			from_here, object);
	}

	template <class T>
	static bool ReleaseSoon(ID identifier,
		const tracked_objects::Location& from_here,
		const T* object) {
		return GetMessageLoopProxyForThread(identifier)->ReleaseSoon(
			from_here, object);
	}

	// Simplified wrappers for posting to the blocking thread pool. Use this
	// for doing things like blocking I/O.
	//
	// The first variant will run the task in the pool with no sequencing
	// semantics, so may get run in parallel with other posted tasks. The second
	// variant will all post a task with no sequencing semantics, and will post a
	// reply task to the origin TaskRunner upon completion.  The third variant
	// provides sequencing between tasks with the same sequence token name.
	//
	// These tasks are guaranteed to run before shutdown.
	//
	// If you need to provide different shutdown semantics (like you have
	// something slow and noncritical that doesn't need to block shutdown),
	// or you want to manually provide a sequence token (which saves a map
	// lookup and is guaranteed unique without you having to come up with a
	// unique string), you can access the sequenced worker pool directly via
	// GetBlockingPool().
	//
	// If you need to PostTaskAndReplyWithResult, use
	// base::PostTaskAndReplyWithResult() with GetBlockingPool() as the task
	// runner.
	static bool PostBlockingPoolTask(const tracked_objects::Location& from_here,
		const base::Closure& task);
	static bool PostBlockingPoolTaskAndReply(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		const base::Closure& reply);
	static bool PostBlockingPoolSequencedTask(
		const std::string& sequence_token_name,
		const tracked_objects::Location& from_here,
		const base::Closure& task);

	// Same as PostWorkerTask but allows specification of the shutdown behavior.
	static bool PostPoolTaskWithShutdownBehavior(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::SequencedWorkerPool::WorkerShutdown shutdown_behavior);

	// Returns the thread pool used for blocking file I/O. Use this object to
	// perform random blocking operations such as file writes or querying the
	// Windows registry.
	static base::SequencedWorkerPool* GetBlockingPool();

	// Callable on any thread.  Returns whether the given well-known thread is
	// initialized.
	static bool IsThreadInitialized(ID identifier);

	// Callable on any thread.  Returns whether you're currently on a particular
	// thread.
	static bool CurrentlyOn(ID identifier);

	// Callable on any thread.  Returns whether the threads message loop is valid.
	// If this returns false it means the thread is in the process of shutting
	// down.
	static bool IsMessageLoopValid(ID identifier);

	// If the current message loop is one of the known threads, returns true and
	// sets identifier to its ID.  Otherwise returns false.
	static bool GetCurrentThreadIdentifier(ID* identifier);

	// Callers can hold on to a refcounted MessageLoopProxy beyond the lifetime
	// of the thread.
	static scoped_refptr<base::MessageLoopProxy> GetMessageLoopProxyForThread(
		ID identifier);

	// Returns a pointer to the thread's message loop, which will become
	// invalid during shutdown, so you probably shouldn't hold onto it.
	//
	// This must not be called before the thread is started, or after
	// the thread is stopped, or it will DCHECK.
	//
	// Ownership remains with the BrowserThread implementation, so you
	// must not delete the pointer.
	static MessageLoop* UnsafeGetMessageLoopForThread(ID identifier);

	// Use these templates in conjuction with RefCountedThreadSafe when you want
	// to ensure that an object is deleted on a specific thread.  This is needed
	// when an object can hop between threads (i.e. IO -> FILE -> IO), and thread
	// switching delays can mean that the final IO tasks executes before the FILE
	// task's stack unwinds.  This would lead to the object destructing on the
	// FILE thread, which often is not what you want (i.e. to unregister from
	// NotificationService, to notify other objects on the creating thread etc).
	template<ID thread>
	struct DeleteOnThread {
		template<typename T>
		static void Destruct(const T* x) {
			if (CurrentlyOn(thread)) {
				delete x;
			}
			else {
				if (!DeleteSoon(thread, FROM_HERE, x)) {
#if defined(UNIT_TEST)
					// Only logged under unit testing because leaks at shutdown
					// are acceptable under normal circumstances.
					LOG(ERROR) << "DeleteSoon failed on thread " << thread;
#endif  // UNIT_TEST
				}
			}
		}
	};
	ThreadsManager() {}
	DISALLOW_COPY_AND_ASSIGN(ThreadsManager);
};


