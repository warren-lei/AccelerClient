/* -------------------------------------------------------------------------
//	FileName	：	base_thread.h
//	Creator		：	chino
//	CreateTime	：	2012/5/28 14:47:35
//	Description	：	From chrome thread model
//
// -----------------------------------------------------------------------*/
#ifndef __BASEFRM_THREADING_BASE_THREAD_H__
#define __BASEFRM_THREADING_BASE_THREAD_H__

#include <string>

#include "base/base_export.h"
#include "base/basictypes.h"
#include "base/callback.h"
#include "base/location.h"
#include "base/message_loop_proxy.h"
#include "base/task_runner_util.h"
#include "base/sequenced_task_runner.h"
#include "base/time.h"


namespace base {

class SequencedWorkerPool;
class WaitableEvent;

class ChromeThreadDelegate;
class ChromeThreadImpl;

class BASE_EXPORT ChromeThread {
public:
	enum ID {
		// 工作线程
		MAIN,

		// UI线程
		UI,

		// IPC
		IO,

		// 事件模型
		EVENT,

		// 插件模型
		PLUGIN,

		// 文件操作
		FILE,

		// ID 计数
		ID_COUNT
	};


	// Post* 方法集， 和 MessageLoop 的一致
	static bool PostTask(ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task);

	static bool PostDelayedTask(ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		int64 delay_ms);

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
		int64 delay_ms);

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

	// 专门用于执行阻塞任务的独立线程池，不在任何ID线程上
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

	static base::SequencedWorkerPool* GetBlockingPool();

	// 同步任务， 一般的API同步调用
	static bool PostWaitableTask(
		ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		int64 delay_ms = 2000);

	// 阻塞任务， 需要用时比较长的任务
	static bool PostBlockingPoolTaskAndWait(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		int64 delay_ms);

	static void TransferBlockingTask(
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::WaitableEvent* done);

	static void SignalBlockingEvent(base::WaitableEvent* blocking_event);

	// 指定在某个ID线程中删除对象
	template <class T>
	static bool DeleteSoon(ID identifier,
		const tracked_objects::Location& from_here,
		const T* object) {
			return GetMessageLoopProxyForThread(identifier)->DeleteSoon(
				from_here, object);
	}

	// 指定在某个ID线程中释放对象
	template <class T>
	static bool ReleaseSoon(ID identifier,
		const tracked_objects::Location& from_here,
		const T* object) {
			return GetMessageLoopProxyForThread(identifier)->ReleaseSoon(
				from_here, object);
	}

	// 当前是否运行在ID线程空间内
	static bool CurrentlyOn(ID identifier);

	// ID线程的消息循环是否有效
	// 返回 false 标识该ID线程正在或已经退出
	static bool IsMessageLoopValid(ID identifier);

	// 获取当前线程的ID
	static bool GetCurrentThreadIdentifier(ID* identifier);

	// 获取指定ID线程的MessageLoopProxy
	// 增加MessageLoopProxy的一次引用，可以独立于MessageLoop之外
	static scoped_refptr<base::MessageLoopProxy> GetMessageLoopProxyForThread(
		ID identifier);

	// 设置线程在进入和退出MessageLoop前后的Init和CleanUp代理接口
	static void SetDelegate(ID identifier, ChromeThreadDelegate* delegate);

	// 指定数据在某个线程空间内销毁
	// 用于 base::RefCountedThreadSafe 的 Traits 参数
	template<ID thread>
	struct DeleteOnThread {
		template<typename T>
		static void Destruct(const T* x) {
			if (CurrentlyOn(thread)) {
				delete x;
			} else {
				if (!DeleteSoon(thread, FROM_HERE, x)) {
				}
			}
		}
	};

	// Sample usage:
	// class Foo
	//     : public base::RefCountedThreadSafe<
	//           Foo, ChromeThread::DeleteOnIOThread> {
	//
	// ...
	//  private:
	//   friend struct ChromeThread::DeleteOnThread<BrowserThread::IO>;
	//   friend class base::DeleteHelper<Foo>;
	//
	//   ~Foo();
	struct DeleteOnMainThread : public DeleteOnThread<MAIN> { };
	struct DeleteOnIOThread : public DeleteOnThread<IO> { };
	struct DeleteOnEventThread : public DeleteOnThread<EVENT> { };
	struct DeleteOnFileThread : public DeleteOnThread<FILE> { };

private:
	friend class ChromeThreadImpl;

	ChromeThread() {}
	DISALLOW_COPY_AND_ASSIGN(ChromeThread);
};


} // namespace base
// -------------------------------------------------------------------------

#endif /* __BASEFRM_THREADING_BASE_THREAD_H__ */
