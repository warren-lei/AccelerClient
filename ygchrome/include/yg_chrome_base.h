/* -------------------------------------------------------------------------
//	FileName	：	ygchrome/yg_chrome_base.h
//	Creator		：	chino
//	CreateTime	：	2012/10/30 17:18:06
//	Description	：	
//
// -----------------------------------------------------------------------*/
#ifndef __YGCHROME_YG_CHROME_BASE_H__
#define __YGCHROME_YG_CHROME_BASE_H__

// Chrome 导出类的入口，主要导出base库里面比较常用和实用的类

#include "base/base_startup.h"					// Chrome启动环境

#ifdef CHROME_LAZY_INSTANCE
	#include "base/lazy_instance.h"			// 延迟创建实例
#endif

#ifdef CHROME_MESSAGE_LOOP
	#include "base/message_loop.h"			// 消息循环
#endif

#ifdef CHROME_PROCESS_UTIL
	#include "base/process_util.h"			// 进程实用工具
#endif

#ifdef CHROME_TIME
	#include "base/time.h"					// 时间
	#include "base/timer.h"					// 定时器
#endif

#ifdef CHROME_REF_COUNT
	#include "base/memory/ref_counted.h"	// 引用计数
#endif

#ifdef CHROME_THREAD_MODEL
	#include "base/threading/chrome_thread.h"			// 线程模型
	#include "base/bind.h"					// 绑定
	#include "base/callback.h"				// 仿函数
	#include "base/location.h"				// 定位调用的代码位置
#endif

#endif /* __YGCHROME_YG_CHROME_BASE_H__ */
