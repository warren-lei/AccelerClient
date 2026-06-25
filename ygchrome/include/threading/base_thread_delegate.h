/* -------------------------------------------------------------------------
//	FileName	：	base_thread_delegate.h
//	Creator		：	chino
//	CreateTime	：	2012/5/28 15:59:19
//	Description	：	
//
// -----------------------------------------------------------------------*/
#ifndef __BASEFRM_THREADING_BASE_THREAD_DELEGATE_H__
#define __BASEFRM_THREADING_BASE_THREAD_DELEGATE_H__

// -------------------------------------------------------------------------
// 线程的 MessageLoop 创建前后，会调用 Init() 和 CleanUp()
// -------------------------------------------------------------------------
namespace base {

class BASE_EXPORT ChromeThreadDelegate {
public:
	virtual ~ChromeThreadDelegate() {}

	// Message loop 开始之前
	virtual void Init() = 0;

	// Message loop 退出之后
	virtual void CleanUp() = 0;
};

} // namespace base
// -------------------------------------------------------------------------

#endif /* __BASEFRM_THREADING_BASE_THREAD_DELEGATE_H__ */
