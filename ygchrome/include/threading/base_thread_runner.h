/* -------------------------------------------------------------------------
//	FileName	：	base_thread_runner.h
//	Creator		：	chino
//	CreateTime	：	2012/9/20 14:42:11
//	Description	：	
//
// -----------------------------------------------------------------------*/
#ifndef __BASEFRM_THREADING_BASE_THREAD_RUNNER_H__
#define __BASEFRM_THREADING_BASE_THREAD_RUNNER_H__

#include "base_thread.h"

namespace base {

class BASE_EXPORT ChromeThreadRunner {
public:
	// 返回 0 创建成功，1 已经创建，-1 创建失败
	static int32 StartThread(ChromeThread::ID id);
	static int32 StopThread(ChromeThread::ID id);
	// 强制删除所有线程
	static int32 ShutDownAllThreads();

private:
	ChromeThreadRunner() {}
	DISALLOW_COPY_AND_ASSIGN(ChromeThreadRunner);
};

} // namespace ygchrome

#endif /* __BASEFRM_THREADING_BASE_THREAD_RUNNER_H__ */
