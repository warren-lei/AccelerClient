#pragma once
#include "StarterLoop.h"
#include "base/at_exit.h"
#include "base/message_loop.h"
#include "CLoginWind.h"
#include "CMainWnd.h"

class ProcessStarter : public StarterLoop::Delegate, public MessageLoop::Dispatcher
{
public:
	ProcessStarter(HINSTANCE instance);
	~ProcessStarter();

	virtual void EarlyInitialization();

	// 创建线程之前需要做的事情
	virtual void PreCreateThreads();

	// 线程池已经创建
	virtual void ThreadsStarted();

	// 表示将要开启消息循环
	virtual void PreMainMessageLoopRun();

	virtual void MainMessageLoopQuit();

	// 表示将要结束线程池
	virtual void ThreadsWillEnd();

	virtual void ProcessWillEixt();

	int getRouteDbCreatedDays();
	
	// 获取系统UAC级别，并调整UAC级别
	void modifyUACLevel();
	// 修改加速相关注册表
	void modifyWinAccReg(); 

protected:
	virtual bool Dispatch(const base::NativeEvent& event);

	// 这个是Chrome Base库的退出管理器
	base::AtExitManager m_exitManager;

	HINSTANCE m_hInstance;

	// 主窗口
	scoped_ptr<CLoginWnd> m_loginWindow;
};

