#include "threading/base_thread_runner.h"

#include "threading/base_thread_impl.h"
/* Chrome */
#include "base/id_map.h"
#include "base/lazy_instance.h"
#include "base/memory/scoped_ptr.h"
#include "base/synchronization/lock.h"

class RunnerImpl {
public:
	RunnerImpl();

	int32 StartThread(base::ChromeThread::ID id);
	int32 StopThread(base::ChromeThread::ID id);
	int32 ShutDownAllThreads();

	void OnChromeThreadDestructor(base::ChromeThread::ID id);
	void OnEmptyChromeThreadDestructor(base::ChromeThread::ID id);


private:
	base::ChromeThreadImpl* GetThread(base::ChromeThread::ID id);

	// 通过base::ChromeThreadImpl的引用计数来维护生命期
	typedef IDMap<base::ChromeThreadImpl> ActivedThreadMap;
	ActivedThreadMap actived_threads_;
	base::Lock lock_;	/* actived_threads_ guard */

	DISALLOW_COPY_AND_ASSIGN(RunnerImpl);
};

RunnerImpl::RunnerImpl() {
	base::ChromeThreadImpl::SetDestructorCallback(
		base::Bind(&RunnerImpl::OnChromeThreadDestructor, base::Unretained(this)));
}

int32 RunnerImpl::StartThread(base::ChromeThread::ID id) {
	base::ChromeThreadImpl* check_exist = GetThread(id);
	if (check_exist) {
		check_exist->AddRef();
		return 1;
	}

	base::Thread::Options* create_option = NULL;
	base::Thread::Options default_option;
	base::Thread::Options io_option(MessageLoop::TYPE_IO, 0);
	base::Thread::Options ui_option(MessageLoop::TYPE_UI, 0);
	switch (id) {
		case base::ChromeThread::MAIN:
		case base::ChromeThread::EVENT:
			create_option = &default_option;
			break;
		case base::ChromeThread::PLUGIN:
		case base::ChromeThread::UI:
			create_option = &ui_option;
			break;
		case base::ChromeThread::IO:
			create_option = &io_option;
			break;
		default:
			return -1;
	}
	base::ChromeThreadImpl* create_thread = new base::ChromeThreadImpl(id);
	create_thread->StartWithOptions(*create_option);
	create_thread->AddRef();

	{
		base::AutoLock lock(lock_);
		actived_threads_.AddWithID(create_thread, static_cast<int32>(id));
	}

	return 0;
}

int32 RunnerImpl::StopThread(base::ChromeThread::ID id) {
	base::ChromeThreadImpl* frm_thread = GetThread(id);
	if (!frm_thread) {
		return -1;
	}
	frm_thread->Release();
	return 0;
}

int32 RunnerImpl::ShutDownAllThreads() {
	base::ChromeThreadImpl::SetDestructorCallback(
		base::Bind(&RunnerImpl::OnEmptyChromeThreadDestructor, base::Unretained(this)));

	base::ChromeThreadImpl* frm_thread = NULL;
	base::AutoLock lock(lock_);
	if (actived_threads_.IsEmpty()) { 
		return 0; 
	}
	ActivedThreadMap::Iterator<base::ChromeThreadImpl> iter(&actived_threads_);
	while (!iter.IsAtEnd()) {
		frm_thread = iter.GetCurrentValue();
		if (frm_thread) {
			while (!frm_thread->HasOneRef()) {
				frm_thread->Release();
			}
			frm_thread->Release();
		}
		actived_threads_.Remove(iter.GetCurrentKey());
		iter.Advance();
	}
	return 0;
}

void RunnerImpl::OnChromeThreadDestructor(base::ChromeThread::ID id) {
	base::AutoLock lock(lock_);
	actived_threads_.Remove(static_cast<int32>(id));
}

void RunnerImpl::OnEmptyChromeThreadDestructor(base::ChromeThread::ID id) {
	id;
}

base::ChromeThreadImpl* RunnerImpl::GetThread(base::ChromeThread::ID id) {
	base::AutoLock lock(lock_);
	return actived_threads_.Lookup(static_cast<int32>(id));
}

static base::LazyInstance<RunnerImpl>/*::Leaky*/
	g_switch = LAZY_INSTANCE_INITIALIZER;

namespace base {

// static 
int32 ChromeThreadRunner::StartThread(base::ChromeThread::ID id) {
	return g_switch.Get().StartThread(id);
}

// static 
int32 ChromeThreadRunner::StopThread(base::ChromeThread::ID id) {
	return g_switch.Get().StopThread(id);
}

// static 
int32 ChromeThreadRunner::ShutDownAllThreads() {
	return g_switch.Get().ShutDownAllThreads();
}

} // namespace base
