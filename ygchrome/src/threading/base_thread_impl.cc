#include "base_thread_impl.h"

#include <string>

#include "base/atomicops.h"
#include "base/bind.h"
#include "base/time.h"
#include "base/synchronization/waitable_event.h"
#include "base/synchronization/lock.h"
#include "base/compiler_specific.h"
#include "base/lazy_instance.h"
#include "base/message_loop.h"
#include "base/message_loop_proxy.h"
#include "base/memory/scoped_ptr.h"
#include "base/threading/sequenced_worker_pool.h"
#include "base/threading/thread_restrictions.h"
#include "threading/base_thread_delegate.h"


// 默认的线程名
static const char* g_thread_names[base::ChromeThread::ID_COUNT] = {
	"YGChromeMainThread",	// MAIN
	"YGChromeUIThread",		// UI
	"YGChromeIOThread",		// IO 
	"YGChromeEventThread",	// EVENT
	"YGChromePluginThread",	// PLUGIN
	"YGChromeFileThread",	// FILE
};

namespace {

// 保存全部 base::ChromeThread 的全局结构
struct ThreadGlobals {
	ThreadGlobals() {
		memset(threads, 0, base::ChromeThread::ID_COUNT * sizeof(threads[0]));
		memset(thread_delegates, 0,
			base::ChromeThread::ID_COUNT * sizeof(thread_delegates[0]));
	}
	// threads 同步锁
	base::Lock lock;

	base::ChromeThreadImpl* threads[base::ChromeThread::ID_COUNT];

	base::ChromeThreadDelegate* thread_delegates[base::ChromeThread::ID_COUNT];
};

struct BlockingPool {
	BlockingPool()
		: blocking_pool(new base::SequencedWorkerPool(3, "CoreBlockingWorker")) {
	}

	const scoped_refptr<base::SequencedWorkerPool> blocking_pool;
};

} // namespace

void RunWaitableTask(const base::Closure& task,
					 base::WaitableEvent* done) {
	task.Run();
	if (done) {
		done->Signal();
	}
}

// 单实例， 延迟创建
static base::LazyInstance<ThreadGlobals>::Leaky 
	g_thread_globals = LAZY_INSTANCE_INITIALIZER;
static base::LazyInstance<BlockingPool>::Leaky
	g_blocking_pool = LAZY_INSTANCE_INITIALIZER;

namespace base { 

base::Callback<void(base::ChromeThread::ID)> ChromeThreadImpl::destructor_callback_;

ChromeThreadImpl::ChromeThreadImpl(ID identifier, const char* thread_name/* = NULL */)
: base::Thread(thread_name?thread_name:g_thread_names[identifier])
, identifier_(identifier) {
	Initialize();
}

// static 
void ChromeThreadImpl::SetDestructorCallback(const base::Callback<void(base::ChromeThread::ID)>& callback) {
	destructor_callback_ = callback;
}

// static 
void ChromeThreadImpl::InitThreadPool() {
	g_blocking_pool.Get();
}

// static
void ChromeThreadImpl::ShutdownThreadPool() {
	g_blocking_pool.Get().blocking_pool->Shutdown();
}

void ChromeThreadImpl::Init() {
	ThreadGlobals& globals = g_thread_globals.Get();

	using base::subtle::AtomicWord;
	AtomicWord* storage =
		reinterpret_cast<AtomicWord*>(&globals.thread_delegates[identifier_]);
	AtomicWord stored_pointer = base::subtle::NoBarrier_Load(storage);
	ChromeThreadDelegate* delegate =
		reinterpret_cast<ChromeThreadDelegate*>(stored_pointer);
	if (delegate)
		delegate->Init();
}

void ChromeThreadImpl::CleanUp() {
	ThreadGlobals& globals = g_thread_globals.Get();

	using base::subtle::AtomicWord;
	AtomicWord* storage =
		reinterpret_cast<AtomicWord*>(&globals.thread_delegates[identifier_]);
	AtomicWord stored_pointer = base::subtle::NoBarrier_Load(storage);
	ChromeThreadDelegate* delegate =
		reinterpret_cast<ChromeThreadDelegate*>(stored_pointer);

	if (delegate)
		delegate->CleanUp();
}

void ChromeThreadImpl::Initialize() {
	ThreadGlobals& globals = g_thread_globals.Get();

	base::AutoLock lock(globals.lock);
	DCHECK(identifier_ >= 0 && identifier_ < ID_COUNT);
	DCHECK(globals.threads[identifier_] == NULL);
	globals.threads[identifier_] = this;
}

ChromeThreadImpl::~ChromeThreadImpl() {
	Stop();

	ThreadGlobals& globals = g_thread_globals.Get();
	base::AutoLock lock(globals.lock);
	globals.threads[identifier_] = NULL;

	if (!destructor_callback_.is_null()) {
		destructor_callback_.Run(identifier_);
	}
#ifndef NDEBUG
	// 确认线程以 ID 枚举的顺序析构
	//for (int i = identifier_ + 1; i < ID_COUNT; ++i) {
	//	DCHECK(!globals.threads[i]) <<
	//		"Threads must be listed in the reverse order that they die";
	//}
#endif
}

// static
bool ChromeThreadImpl::PostTaskHelper(
									   base::ChromeThread::ID identifier,
									   const tracked_objects::Location& from_here,
									   const base::Closure& task,
									   base::TimeDelta delay,
									   bool nestable) {
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	base::ChromeThread::ID current_thread;
	bool guaranteed_to_outlive_target_thread =
		GetCurrentThreadIdentifier(&current_thread) &&
		current_thread <= identifier;

	ThreadGlobals& globals = g_thread_globals.Get();
	if (!guaranteed_to_outlive_target_thread)
		globals.lock.Acquire();

	MessageLoop* message_loop = globals.threads[identifier] ?
		globals.threads[identifier]->message_loop() : NULL;
	if (message_loop) {
		if (nestable) {
			message_loop->PostDelayedTask(from_here, task, delay);
		} else {
			message_loop->PostNonNestableDelayedTask(from_here, task, delay);
		}
	}

	if (!guaranteed_to_outlive_target_thread)
		globals.lock.Release();

	return !!message_loop;
}


class ThreadMessageLoopProxy : public base::MessageLoopProxy {
public:
	explicit ThreadMessageLoopProxy(base::ChromeThread::ID identifier)
		: id_(identifier) {
	}

	// MessageLoopProxy implementation.
	virtual bool PostDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task, int64 delay_ms) OVERRIDE {
			return base::ChromeThread::PostDelayedTask(id_, from_here, task, delay_ms);
	}
	virtual bool PostDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task, base::TimeDelta delay) OVERRIDE {
			return base::ChromeThread::PostDelayedTask(id_, from_here, task, delay);
	}

	virtual bool PostNonNestableDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		int64 delay_ms) OVERRIDE {
			return base::ChromeThread::PostNonNestableDelayedTask(id_, from_here, task,
				delay_ms);
	}
	virtual bool PostNonNestableDelayedTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::TimeDelta delay) OVERRIDE {
			return base::ChromeThread::PostNonNestableDelayedTask(id_, from_here, task,
				delay);
	}

	virtual bool RunsTasksOnCurrentThread() const OVERRIDE {
		return base::ChromeThread::CurrentlyOn(id_);
	}

protected:
	virtual ~ThreadMessageLoopProxy() {}

private:
	base::ChromeThread::ID id_;
	DISALLOW_COPY_AND_ASSIGN(ThreadMessageLoopProxy);
};

// static
bool base::ChromeThread::CurrentlyOn(ID identifier) {
	base::ThreadRestrictions::ScopedAllowSingleton allow_singleton;
	ThreadGlobals& globals = g_thread_globals.Get();
	base::AutoLock lock(globals.lock);
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	return globals.threads[identifier] &&
		globals.threads[identifier]->message_loop() ==
		MessageLoop::current();
}

// static
bool base::ChromeThread::IsMessageLoopValid(ID identifier) {
	if (g_thread_globals == NULL)
		return false;

	ThreadGlobals& globals = g_thread_globals.Get();
	base::AutoLock lock(globals.lock);
	DCHECK(identifier >= 0 && identifier < ID_COUNT);
	return globals.threads[identifier] &&
		globals.threads[identifier]->message_loop();
}

// static
bool base::ChromeThread::PostTask(ID identifier,
							const tracked_objects::Location& from_here,
							const base::Closure& task) {
	return ChromeThreadImpl::PostTaskHelper(
		identifier, from_here, task, base::TimeDelta(), true);
}

// static
bool base::ChromeThread::PostDelayedTask(ID identifier,
								   const tracked_objects::Location& from_here,
								   const base::Closure& task,
								   int64 delay_ms) {
	return ChromeThreadImpl::PostTaskHelper(
		identifier,
		from_here,
		task,
		base::TimeDelta::FromMilliseconds(delay_ms),
		true);
}

// static
bool base::ChromeThread::PostDelayedTask(ID identifier,
								   const tracked_objects::Location& from_here,
								   const base::Closure& task,
								   base::TimeDelta delay) {
	return ChromeThreadImpl::PostTaskHelper(
		identifier, from_here, task, delay, true);
}

// static
bool base::ChromeThread::PostNonNestableTask(
									   ID identifier,
									   const tracked_objects::Location& from_here,
									   const base::Closure& task) {
	return ChromeThreadImpl::PostTaskHelper(
		identifier, from_here, task, base::TimeDelta(), false);
}

// static
bool base::ChromeThread::PostNonNestableDelayedTask(
	ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	int64 delay_ms) {
	return ChromeThreadImpl::PostTaskHelper(
		identifier,
		from_here,
		task,
		base::TimeDelta::FromMilliseconds(delay_ms),
		false);
}

// static
bool base::ChromeThread::PostNonNestableDelayedTask(
	ID identifier,
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	base::TimeDelta delay) {
	return ChromeThreadImpl::PostTaskHelper(
		identifier, from_here, task, delay, false);
}

// static
bool base::ChromeThread::PostTaskAndReply(
									ID identifier,
									const tracked_objects::Location& from_here,
									const base::Closure& task,
									const base::Closure& reply) {
	return GetMessageLoopProxyForThread(identifier)->PostTaskAndReply(from_here,
		task,
		reply);
}

// static
bool base::ChromeThread::PostBlockingPoolTask(
	const tracked_objects::Location& from_here,
	const base::Closure& task) {
	return g_blocking_pool.Get().blocking_pool->PostWorkerTask(from_here, task);
}

bool base::ChromeThread::PostBlockingPoolTaskAndReply(
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	const base::Closure& reply) {
	return g_blocking_pool.Get().blocking_pool->PostTaskAndReply(
		from_here, task, reply);
}

// static
bool base::ChromeThread::PostBlockingPoolSequencedTask(
	const std::string& sequence_token_name,
	const tracked_objects::Location& from_here,
	const base::Closure& task) {
	return g_blocking_pool.Get().blocking_pool->PostNamedSequencedWorkerTask(
		sequence_token_name, from_here, task);
}

// static 
void base::ChromeThread::SignalBlockingEvent(base::WaitableEvent* blocking_event) {
	if (blocking_event) {
		blocking_event->Signal();
	}
}

// static
base::SequencedWorkerPool* base::ChromeThread::GetBlockingPool() {
	return g_blocking_pool.Get().blocking_pool;
}

// static 
bool base::ChromeThread::PostWaitableTask(ID identifier,
								  const tracked_objects::Location& from_here,
								  const base::Closure& task,
								  int64 delay_ms /* = 2000 */) 
{
	DCHECK(MessageLoop::current() == NULL);
	base::WaitableEvent wait_task_done(true, false);
	bool done = PostTask(identifier,
		from_here,
		base::Bind(&RunWaitableTask, task, &wait_task_done));
	if (!done)
		return done;

	// 只有调试PostWaitableTask方法时，才有意义，否则会影响流程。by ZC. 2013-3-28 12:19
//#ifdef _DEBUG
//	delay_ms = INFINITE;
//#endif
	return wait_task_done.TimedWait(base::TimeDelta::FromMilliseconds(delay_ms));
}

// static 
bool base::ChromeThread::PostBlockingPoolTaskAndWait(
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	int64 delay_ms) {
		base::WaitableEvent wait_task_done(true, false);
		PostBlockingPoolTask(from_here,
			base::Bind(&base::ChromeThread::TransferBlockingTask, from_here, task, &wait_task_done));
		return wait_task_done.TimedWait(base::TimeDelta::FromMilliseconds(delay_ms));
}

// static 
void base::ChromeThread::TransferBlockingTask(
	const tracked_objects::Location& from_here,
	const base::Closure& task,
	base::WaitableEvent* done) {
		PostBlockingPoolTaskAndReply(from_here, task,
			base::Bind(&base::ChromeThread::SignalBlockingEvent, done));
}

// static
bool base::ChromeThread::GetCurrentThreadIdentifier(ID* identifier) {
	if (g_thread_globals == NULL)
		return false;

	base::ThreadRestrictions::ScopedAllowSingleton allow_singleton;
	MessageLoop* cur_message_loop = MessageLoop::current();
	ThreadGlobals& globals = g_thread_globals.Get();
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
base::ChromeThread::GetMessageLoopProxyForThread(ID identifier) {
	scoped_refptr<base::MessageLoopProxy> proxy(
		new ThreadMessageLoopProxy(identifier));
	return proxy;
}

// static
void base::ChromeThread::SetDelegate(ID identifier,
								 ChromeThreadDelegate* delegate) {
	using base::subtle::AtomicWord;
	ThreadGlobals& globals = g_thread_globals.Get();
	AtomicWord* storage = reinterpret_cast<AtomicWord*>(
		&globals.thread_delegates[identifier]);
	AtomicWord old_pointer = base::subtle::NoBarrier_AtomicExchange(
		storage, reinterpret_cast<AtomicWord>(delegate));

	// This catches registration when previously registered.
	DCHECK(!delegate || !old_pointer);
}

} // namespace base