/* -------------------------------------------------------------------------
//	FileName	：	base_thread_impl.h
//	Creator		：	chino
//	CreateTime	：	2012/5/25 16:28:20
//	Description	：	
//
// -----------------------------------------------------------------------*/
#ifndef __BASEFRM_THREADING_BASE_THREAD_IMPL_H__
#define __BASEFRM_THREADING_BASE_THREAD_IMPL_H__

#include "threading/base_thread.h"
/* Chrome */
#include "base/threading/thread.h"
#include "base/memory/ref_counted.h"
#include "base/callback.h"

// -------------------------------------------------------------------------
// ChromeThread 实现类，具有 base::Thread 的特性
// -------------------------------------------------------------------------
namespace base {
	
class WaitableEvent;


class ChromeThreadImpl : 
	public base::ChromeThread, 
	public base::Thread,
	public base::RefCountedThreadSafe<ChromeThreadImpl> {
public:
	ChromeThreadImpl(ID identifier, const char* thread_name = NULL);

	static void SetDestructorCallback(const base::Callback<void(base::ChromeThread::ID)>& callback);

	// 执行阻塞任务的线程池
	static void InitThreadPool();
	static void ShutdownThreadPool();

protected:
	// base::Thread
	virtual void Init() OVERRIDE;
	virtual void CleanUp() OVERRIDE;

private:
	friend class ChromeThread;

	friend class base::RefCountedThreadSafe<ChromeThreadImpl>;
	friend class RunnerImpl;
	~ChromeThreadImpl();

	static bool PostTaskHelper(
		ChromeThread::ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::TimeDelta delay,
		bool nestable);


	void Initialize();

	// 当前线程ID
	ID identifier_;

	static base::Callback<void(base::ChromeThread::ID)> destructor_callback_;

	DISALLOW_COPY_AND_ASSIGN(ChromeThreadImpl);
};


} // namespace base
// -------------------------------------------------------------------------

#endif /* __BASEFRM_THREADING_BASE_THREAD_IMPL_H__ */
