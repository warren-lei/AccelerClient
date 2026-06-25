#pragma once

#include "stdafx.h"
#include "AbstractCommunication.h"
#include "ParentHWND.h"
#include "ListEx.h"
#include "base/memory/weak_ptr.h"
#include "base/timer.h"
#include "WindowDrawer.h" 
#include "CSliderWnd.h"
#include "CNoticeWnd.h"

#define TIMER_ID_000 (1000) // 滑窗会员中心定时器
#define TIMER_ID_001 (1001) // 滑窗定时器
#define TIMER_ACCELERATION_FAIL (1002) // 加速过程定时器（超过90s终止加速，下发加速失败消息） 
#define TIMER_ACCELERATION_SUCCESS (1003) // 加速成功时长定时器
#define TIMER_ACCELERATION_TOO_OFTEN (1004) // 加速太频繁，重新加速倒计时定时器

class CMainWnd : public WindowImplBase, public AbstractCommunication
{
public:
	CMainWnd(AbstractLoginMain* abstractLloginMain);
	~CMainWnd();

public:
	void InitWindow();
	void Notify(TNotifyUI& msg);
	LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT LocationChange(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);//定时器
	LRESULT OnTrayMenuClick(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);//托盘菜单
	LRESULT OnCheckUpdating(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);//检查更新
	LRESULT OnSetMainWndNodeLabel(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled);
	LPCTSTR GetWindowClassName() const;
	CDuiString GetSkinFile();

	void setSliderWnd(CSliderWnd* wnd);
	void setParentHWND(ParentHWND* wnd);
	//切换页面
	void switchPage(LPCTSTR pagename);
	void initMainWndData();

	//窗口滑动相关
	void showSliderWnd();
	void windowAnimation();

	//加速过程的回调函数
	void setAccelerVpnEvent(const VaieeVpnEvent accEvent);
	//标准时间计时器，返回时间格式00:00:00
	string formatTimer(time_t tTime);

	void beginCheckUpdating();
	void stopAccOperation();
	// 会员时长不足3天提示窗口
	void memberDurationPromptWnd();
protected:
	void OnClickSpeedSet(TNotifyUI& msg);
	void OnClickGameSpeed();
	void OnClickSwichAccount(TNotifyUI& msg);

private:
	virtual void showWindow(LPCTSTR page) override;
	virtual void hideWindow() override;
	virtual void reacceleration() override;
	virtual bool getMainWndIsMin() override;
	virtual void setSpeedModeLabel(LPCTSTR lpMode) override;
	virtual void setNodeLabel() override;
	virtual void updateNodeMsg(GetNodeCallBack func, unsigned long dwUser, std::string lpServerName = "") override;
	virtual std::wstring getCurrentNodeName() override;  //当前加速节点名字
	virtual std::wstring getCurrentNodeIP() override;  //当前加速节点名字
	virtual void stopAccMsg() override;

private:
	void exitClient();
	
	void showAccNormalPage();;

	void openMainPanel();
	void setGameSpeedBtnStatus(int barStatus);
	//开起加速的线程
	void beginGameSpeedThread();

	int getZipFile(const TCHAR *file);
	void loadImageFromMemory(CButtonUI* button, int liGameID);
	void loadImageFromMemory(const std::vector<CButtonUI*>& buttons, int liGameID);
	void loadButtonResourceComplete(const base::WeakPtr<CButtonUI>& button, int lbGameID, const std::wstring& path, bool success);
	void loadButtonsResourceComplete(const std::vector<CButtonUI*>& buttons, int lbGameID, const std::wstring& path, bool success);
	// 通知加速开始/停止
	void notifyAccStarted();
	void notifyAccStoped();
	/*
	*如果server route 存在默认路由
	*需要在智能加速的条件下加速默认路由
	*/
	void appendSmartRoute(std::string &smartRoute);
	void switchAccoutOperation();

	void getNodeList(std::string lpServerName = "");
	void accReturn(UINT uMsg, BOOL& bHandled);
	void startPingNodeThread();
	void serverNodeRouteOperation(vector<NodeServerInfo> nodeVec);

private:
	CLabelUI* m_versionLabel;
	CLabelUI* m_popWndLabelTitle;
	/*窗口控件*/
	CTabLayoutUI* m_switchPage;

	CButtonUI* m_minBtn;
	CButtonUI* m_closeBtn;
	CButtonUI* m_startAcceleratingBtn;
	CButtonUI* m_startAcceleratingAgainBtn; //重新加速
	CButtonUI* m_stopAcceleratingBtn;
	CButtonUI* m_checkUpdateBtn;// 检查更新
	/*菜单栏控件*/
	CButtonUI* m_accountOperateBtn;
	CButtonUI* m_switchAccoutBtn;
	CButtonUI* m_exitBtn;
	CButtonUI* m_memberInfoBtn;
	CButtonUI* m_toolBoxBtn;//工具箱栏按钮

	CLabelUI* m_gameNameNormal;

	/*加速中界面控件*/
	CLabelUI* m_speedBtnStatusLab;
	CLabelUI* m_gameNameSpeeding;//正在加速中的游戏名字
	CButtonUI* m_gameIconSpeeding;
	CButtonUI* m_gameIconNormal;
	
	/*加速成功界面控件*/
	CLabelUI* m_gameNameSuccessLab;
	CLabelUI* m_accSuccessTipsLab;//加速成功界面的提示信息
	CLabelUI* m_accSuccessTimeLab;//加速时长

	/*加速失败界面控件*/
	CLabelUI* m_gameNameErr;
	CLabelUI* m_gameStatusErr;
	CButtonUI* m_gameIconErr;

	CVerticalLayoutUI* m_menuVer;
	CHorizontalLayoutUI* m_bottomHor;
	CButtonUI* m_accSettingBtn; // 加速设置按钮

	CLabelUI* m_nodeLabel;
	CLabelUI* m_speedModeLabel;

	CTrayIcon m_trayIcon;

	CHorizontalLayoutUI* m_warningWnd;
	CButtonUI* m_warningOkBtn;
	CButtonUI* m_warningCancelBtn;
	CButtonUI* m_closeWarningWndBtn;
	CTextUI* m_warningText;
	//更新升级
	CHorizontalLayoutUI* m_updateCheckingWnd; //检查更新窗口
	CHorizontalLayoutUI* m_noNeedUpdateWnd; //无需更新窗口
	CHorizontalLayoutUI* m_needUpdatingWnd; //需要更新窗口
	CTextUI* m_noNeedUpdateText;
	CTextUI* m_needUpdateText;

	CButtonUI* m_updateCheckingCloseBtn;
	CButtonUI* m_noNeedUpdateCloseBtn;
	CButtonUI* m_noNeedUpdateOkBtn;
	CButtonUI* m_needUpdatingCloseBtn;
	CButtonUI* m_needUpdatingBtn;
	CButtonUI* m_needUpdatingCancelBtn;
	
	CButtonUI* m_rechargeBtn;

private:
	AbstractLoginMain* m_communication;
	CSliderWnd * m_sliderWnd;
	ParentHWND* m_parentWnd;
	wstring m_currentTabName;//当前Tab页面
	wstring m_user;
	wstring m_userDefaultGame;
	int m_gamePage;//当前页
	WindowDrawer* m_windowDrawer;

	/*窗口移动定时器*/
	base::Timer m_moveWndTimer;
	base::Timer m_delayTimer;
	base::Timer m_clientNotieTimer;
	base::Timer m_sliderVipWndTimer;
	int m_moveWindowSpeed;

	string m_smartRouteTable;//智能路由表
	bool m_isSwichAccount;//判断是否进行了切换账号的操作
	int m_accelerationFailedTimer;
	int m_accelerationSuccessTime;
	int m_pingAccNodeTimer;
	int m_accelerationTooOftenTimer;

	//手动选择节点
	vector<_NodeServerInfo> m_nodeList; //节点列表
	GetNodeCallBack m_nodeCallBack;
	unsigned long m_nodeUser;
	//更新链接
	wstring m_updateUrl;

	base::Timer m_accPingNodeTimer;
	CNoticeWnd* m_clientNoticeWnd;

public:

	//加速相关参数
	struct AccParam
	{
		vector<std::wstring>  accModeName;
		int accModeNum;		
		std::wstring netDelay;
		std::wstring serverIP;
		std::wstring currentNodeName;
		int speedModeNum;

		AccParam() 
		{
			accModeName.push_back(_T("IPSec"));
			accModeName.push_back(_T("L2TP"));
			accModeName.push_back(_T("PPTP"));
			accModeName.push_back(_T("OpenVPN"));
			accModeName.push_back(_T("openconnect"));
		}
	}m_accParam;
};