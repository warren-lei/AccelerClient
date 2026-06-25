/* -------------------------------------------------------------------------
//	FileName	：	base_startup.h
//	Creator		：	chino
//	CreateTime	：	2012/10/30 20:01:20
//	Description	：	
//
// -----------------------------------------------------------------------*/
#ifndef __YGCHROME_STARTUP_BASE_STARTUP_H__
#define __YGCHROME_STARTUP_BASE_STARTUP_H__
#pragma once

#include "base/base_export.h"
#include "base/basictypes.h"


namespace base {

class BASE_EXPORT StartUpMain {
public:
	// 返回 0 初始化成功， 1 已经被初始化，调用者不应该再调用
	// ShutdownChromeLib 来反初始化
	static int32 StartupChromeLib();

	static void ShutdownChromeLib();

};

} // namespace base


#endif /* __YGCHROME_STARTUP_BASE_STARTUP_H__ */
