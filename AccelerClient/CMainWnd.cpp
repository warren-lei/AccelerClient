#include "stdafx.h"
#include "CLoginWind.h"
#include "CMainWnd.h"
#include "GlobalData.h"
#include "unzip.h"
#include "base/stringprintf.h"
#include "ProfileWapper.h"
#include "util.h"
#include "Threads/ThreadsManager.h"
#include "notification/notification_service.h"
#include "notification/notification_types.h"
#include "sqlite/SqliteManager.h"
#include "Ping/PingIpAddress.h"
#include "SystemInfo.h"

#include<future> 

CMainWnd::CMainWnd(AbstractLoginMain* abstractLloginMain)
	: m_moveWndTimer(false, true)
	, m_delayTimer(false, false)
	, m_gamePage(0)
	, m_moveWindowSpeed(0)
	, m_sliderWnd(NULL)
	, m_communication(abstractLloginMain)
	, m_accelerationFailedTimer(90)
	, m_accelerationSuccessTime(0)
	, m_accelerationTooOftenTimer(20)
	, m_accPingNodeTimer(false, true)
	, m_clientNotieTimer(false, true)
	, m_sliderVipWndTimer(false, true)
{	
	m_windowDrawer = new WindowDrawer();
	m_clientNoticeWnd = new CNoticeWnd(this);
}

CMainWnd::~CMainWnd()
{
	m_trayIcon.DeleteTrayIcon();
	if (m_windowDrawer != NULL)
	{
		delete m_windowDrawer;
		m_windowDrawer = NULL;
	}

	if (m_clientNoticeWnd != NULL)
	{
		delete m_clientNoticeWnd;
		m_clientNoticeWnd = NULL;
	}
}

void AccelerEventCallBack(const VaieeVpnEvent& event, unsigned long dwUser)
{
	CMainWnd* pMain = (CMainWnd*)dwUser;
	if (pMain != NULL)
	{
		ThreadsManager::PostTask(ThreadsManager::UI, FROM_HERE
			    , base::Bind(&CMainWnd::setAccelerVpnEvent
				, base::Unretained(pMain)
				, event));
	}
}

void CMainWnd::InitWindow()
{
	SetIcon(IDI_ACCELERCLIENT);

	m_versionLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("version_label")));
	m_popWndLabelTitle = static_cast<CLabelUI*>(m_pm.FindControl(_T("pop_wnd_tile")));
	m_minBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"main_wnd_min"));
	m_closeBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"main_wnd_close"));
	m_accountOperateBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"account_operater_btn"));
	m_startAcceleratingBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"begin_speed_btn"));
	m_startAcceleratingAgainBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"speed_btn_new"));
	m_stopAcceleratingBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"stop_speed_btn"));
	m_checkUpdateBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"check_update_btn"));
	m_menuVer = static_cast<CVerticalLayoutUI*>(m_pm.FindControl(L"account_operater_layout"));
	m_switchPage = static_cast<CTabLayoutUI*>(m_pm.FindControl(_T("main_wnd_switch")));
	//菜单栏
	m_switchAccoutBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"switchAccount"));
	m_exitBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"loginOut"));
	m_memberInfoBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"vipinfo"));
	m_gameNameNormal = static_cast<CButtonUI*>(m_pm.FindControl(_T("speed_game")));
	m_gameNameSpeeding = static_cast<CLabelUI*>(m_pm.FindControl(_T("speeding_game_name")));
	m_gameIconSpeeding = static_cast<CButtonUI*>(m_pm.FindControl(_T("game_icon_ing")));	
	m_toolBoxBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("repair_tools_btn")));

	m_accSuccessTipsLab = static_cast<CLabelUI*>(m_pm.FindControl(_T("game_time_proval")));
	m_gameNameSuccessLab = static_cast<CLabelUI*>(m_pm.FindControl(_T("speedgame_suc")));
	m_gameIconNormal = static_cast<CButtonUI*>(m_pm.FindControl(_T("game_icon_btn")));
	m_speedBtnStatusLab = static_cast<CLabelUI*>(m_pm.FindControl(_T("begin_speeding_btn")));
	m_accSuccessTimeLab = static_cast<CLabelUI*>(m_pm.FindControl(_T("acc_time_label")));
	/*加速失败界面控件*/
    m_gameNameErr = static_cast<CLabelUI*>(m_pm.FindControl(_T("speedgame_ingerr")));
	m_gameStatusErr = static_cast<CLabelUI*>(m_pm.FindControl(_T("speed_status_ingerr")));
	m_gameIconErr = static_cast<CButtonUI*>(m_pm.FindControl(_T("gameerr_icon_btn")));

	m_bottomHor = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("bottom_menu_wnd")));
	m_accSettingBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("setting_btn")));

	m_nodeLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("node_label")));
	m_speedModeLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("speed_mode_label")));

	m_warningWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("warning_wnd")));
	m_warningOkBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("warning_btn_ok")));
	m_warningCancelBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("warning_btn_cancel")));
	m_warningText = static_cast<CTextUI*>(m_pm.FindControl(_T("warning_text")));
	m_closeWarningWndBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("pop_wnd_close")));
	//更新升级
	m_updateCheckingWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("updating_wnd")));
	m_noNeedUpdateWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("no_update_wnd")));
	m_needUpdatingWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("need_update_wnd")));
	m_noNeedUpdateText = static_cast<CTextUI*>(m_pm.FindControl(_T("no_update_text")));
	m_needUpdateText = static_cast<CTextUI*>(m_pm.FindControl(_T("need_update_text")));
	m_updateCheckingCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("updating_close")));
	m_noNeedUpdateCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("no_update_close")));
	m_noNeedUpdateOkBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("no_update_ok")));
	m_needUpdatingCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("need_update_close")));
	m_needUpdatingBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("need_update_ok")));
	m_needUpdatingCancelBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("cancel_update")));

	m_rechargeBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("recharge_btn")));

	m_warningText->SetText(L"加速过程中切换账号将导致加速停止\n您确定要切换吗？");

	TCHAR tNoNeedUpdateInfo[1024] = L"";
	wsprintf(tNoNeedUpdateInfo, _T("您当前使用的版本是最新版本\n版本号%s，无需更新升级"), g_wCurrentVersion.c_str());
	m_noNeedUpdateText->SetText(tNoNeedUpdateInfo);

	TCHAR tNeedUpdateInfo[1024] = L"";
	wsprintf(tNeedUpdateInfo, _T("检测到有版本更新，当前版本%s\n是否需要进行升级？"), g_wCurrentVersion.c_str());
	m_needUpdateText->SetText(tNeedUpdateInfo);

	m_versionLabel->SetText(g_wVersionName.c_str());
	m_popWndLabelTitle->SetText(g_wVersionName.c_str());
}

void CMainWnd::Notify(TNotifyUI& msg)
{
	if(msg.sType == _T("windowinit"))
	{
		TCHAR ver[50];
		wsprintf(ver, _T("%s %s"), g_wVersionName.c_str(), g_wCurrentVersion.c_str());
		m_trayIcon.CreateTrayIcon(m_hWnd, IDI_ACCELERCLIENT, ver);

		m_windowDrawer->Create(m_hWnd, g_wVersionName.c_str(), UI_WNDSTYLE_CHILD, WS_EX_WINDOWEDGE, 0, 0);
		m_windowDrawer->SetParentHWND(m_hWnd);
		m_windowDrawer->ShowWindow(false);

		m_clientNoticeWnd->Create(NULL, g_wVersionName.c_str(), UI_WNDSTYLE_DIALOG, WS_EX_TOOLWINDOW);
		m_clientNoticeWnd->ShowWindow(false);
		//m_clientNoticeWnd->requestNoticeInfo();
		// 开启定时器，拉取公告信息
		//m_clientNotieTimer.Start(FROM_HERE, base::TimeDelta::FromMinutes(5), base::Bind(&CNoticeWnd::requestNoticeInfo, base::Unretained(m_clientNoticeWnd)));

		memberDurationPromptWnd();
	}
	else if (msg.sType == _T("click"))
	{
		CButtonUI* button = static_cast<CButtonUI*>(msg.pSender);
		wstring gamename = button->GetText();
		if (msg.pSender == m_minBtn)
		{
			::SendMessage(m_parentWnd->GetHWND(), WM_SYSCOMMAND, SC_MINIMIZE, 0);
			m_parentWnd->setIsMinWnd(true);
		}
		else if (msg.pSender == m_closeBtn)
		{
			ShowWindow(SW_HIDE);	
			if (m_sliderWnd && m_parentWnd)
			{
				m_sliderWnd->ShowWindow(SW_HIDE);
				m_parentWnd->ShowWindow(SW_HIDE);
			}
			else
			{
				exitClient();//如果最小化到托盘出错就直接退出
			}
		}
		else if (msg.pSender == m_accountOperateBtn)
		{
			if (!m_menuVer->IsVisible())
			{
				m_menuVer->SetVisible(true);
			}
			else
			{
				m_menuVer->SetVisible(false);
			}
		}
		else if (msg.pSender == m_memberInfoBtn)
		{
			m_menuVer->SetVisible(false);
			m_sliderWnd->SwitchPage(_T("tab_VIP"));
			m_moveWindowSpeed = 20;
			showSliderWnd();
		}
		else if (msg.pSender == m_toolBoxBtn)
		{
			m_menuVer->SetVisible(false);
			m_sliderWnd->SwitchPage(_T("tab_tool"));
			m_moveWindowSpeed = 20;
			showSliderWnd();
		}
		else if (msg.pSender == m_updateCheckingCloseBtn || msg.pSender == m_noNeedUpdateCloseBtn 
			|| msg.pSender == m_needUpdatingCloseBtn || msg.pSender == m_noNeedUpdateOkBtn || msg.pSender == m_needUpdatingCancelBtn)
		{
			m_updateCheckingWnd->SetVisible(false);
			m_noNeedUpdateWnd->SetVisible(false);
			m_needUpdatingWnd->SetVisible(false);
		}
		else if (msg.pSender == m_needUpdatingBtn)
		{
			wstring rootDir = util::GetCurrentProcessRootDir() + L"\\updater.exe";
			HINSTANCE hRet = ::ShellExecute(m_hWnd, L"open", rootDir.c_str(), m_updateUrl.c_str(), NULL, SW_SHOWNORMAL);
			
			// If the function succeeds, it returns a value greater than 32
			if ((DWORD)hRet > 32)
			{
				exitClient();
			}
			else
			{
				VLOG(2) << "shell execute return an error value: " << hRet;
			}
		}
		else if (msg.pSender == m_startAcceleratingBtn || msg.pSender == m_startAcceleratingAgainBtn)
		{
			OnClickGameSpeed();
		}
		else if (msg.pSender == m_stopAcceleratingBtn)
		{
			stopAccOperation();
		}
		else if (msg.pSender == m_accSettingBtn)
		{
			OnClickSpeedSet(msg);
		}
		else if (msg.pSender == m_checkUpdateBtn)
		{
			m_updateCheckingWnd->SetVisible(true);
			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CMainWnd::beginCheckUpdating, base::Unretained(this)));
		}
		else if (msg.pSender == m_switchAccoutBtn)
		{
			OnClickSwichAccount(msg);
		}
		else if (msg.pSender == m_warningOkBtn)
		{
			switchAccoutOperation();
		}
		else if (msg.pSender == m_warningCancelBtn || msg.pSender == m_closeWarningWndBtn)
		{
			m_warningWnd->SetVisible(false);
		}
		else if (msg.pSender == m_exitBtn)
		{
			exitClient();			
		}
		else if (msg.pSender == m_rechargeBtn)
		{
			CPayWnd* m_payWindow = new CPayWnd();
			if (m_payWindow == NULL)
			{
				return;
			}
			m_payWindow->Create(m_hWnd, _T(""), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);
			m_payWindow->CenterWindow();
			m_payWindow->ShowWindow();
		}
	}
	else if (msg.sType == _T("killfocus"))
	{
		if (msg.ptMouse.x < 239 || msg.ptMouse.x > 327 || msg.ptMouse.y > 161)
		{
			if (m_menuVer->IsVisible())
			{
				m_menuVer->SetVisible(false);
			}
		}
	}
}

DuiLib::CDuiString CMainWnd::GetSkinFile()
{
	return _T("MainWnd.xml");
}

void CMainWnd::setSliderWnd(CSliderWnd * wnd)
{
	m_sliderWnd = wnd;
}

void CMainWnd::setParentHWND(ParentHWND * wnd)
{
	m_parentWnd = wnd;
}

LPCTSTR CMainWnd::GetWindowClassName(void) const
{
	return _T("MainWnd");
}


LRESULT CMainWnd::OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;
	PostQuitMessage(0L);
	return 0;
}

LRESULT CMainWnd::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret = WindowImplBase::HandleMessage(uMsg, wParam, lParam);
	return ret;
}

LRESULT CMainWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;

	switch (uMsg)
	{
	case WM_MOVE://WM_WINDOWPOSCHANGED:
		LocationChange(uMsg, wParam, lParam, bHandled);
		break;
	case WM_ACC_RETURN:
		accReturn(wParam, bHandled);
		break;
	case WM_MENUCLICK:
		OnTrayMenuClick(uMsg, wParam, lParam, bHandled);
		break;
	case WM_POPMOVE:
		RECT rec;
		GetWindowRect(this->GetHWND(), &rec);
		MoveWindow(this->GetHWND(), wParam, lParam, rec.right - rec.left, rec.bottom - rec.top, SWP_NOSIZE);
		break;
	case WM_TIMER:        
		lRes = OnTimer(uMsg, wParam, lParam, bHandled);
		break;
	case WM_UPDATING_MESSAGE:
		lRes = OnCheckUpdating(uMsg, wParam, lParam, bHandled);
		break;
	case WM_SET_NODE_LABEL_MSG:
		lRes = OnSetMainWndNodeLabel(uMsg, wParam, lParam, bHandled);
		break;
	default:
		break;
	}

	if (lParam == WM_RBUTTONUP)
	{
		::SetForegroundWindow(this->m_hWnd);
		CMenuWnd* pMenu = new CMenuWnd();
		CDuiPoint point;
		GetCursorPos(&point);
		point.x -= 100;
		point.y -= 104;
		pMenu->Init(NULL, _T("Menu_Tray.xml"), point, &m_pm);
		pMenu->ResizeMenu();
	}
	else if (lParam == WM_LBUTTONDBLCLK || lParam == WM_LBUTTONUP)
	{
		openMainPanel();
	}
	return lRes;
}

LRESULT CMainWnd::LocationChange(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	if (m_sliderWnd != NULL && IsWindowVisible(m_sliderWnd->GetHWND()))
	{
		RECT rec;
		GetWindowRect(m_hWnd, &rec);
		MoveWindow(m_sliderWnd->GetHWND(), rec.left + 360, rec.top + 40, 382, 480, true);
	}

	return 0;
}

LRESULT CMainWnd::OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	if (TIMER_ID_000 == wParam)
	{
		m_sliderWnd->SwitchPage(_T("tab_VIP"));
		m_moveWindowSpeed = 20;
		showSliderWnd();
	}
	else if (TIMER_ID_001 == wParam)
	{
		windowAnimation();
	}
	else if (TIMER_ACCELERATION_FAIL == wParam)
	{
		m_accelerationFailedTimer--;

		if (m_accelerationFailedTimer <= 0)
		{
			StopDial();
			//AccelerNetwork_DeInit();
			accState = ACCELER_STATE::ACC_NORMAL;
			m_gameStatusErr->SetVisible(true);
			m_gameStatusErr->SetText(_T("加速失败，请更换加速模式重新加速"));
			switchPage(_T("acc_failed_wnd"));
			m_accelerationFailedTimer = 60;

		}
	}
	else if (TIMER_ACCELERATION_SUCCESS == wParam)
	{
		m_accelerationSuccessTime++;
		wstring accTime = stringToWstring(formatTimer(m_accelerationSuccessTime));
		wstring accTimeStr = L"已加速：" + accTime;
		m_accSuccessTimeLab->SetText(accTimeStr.c_str());
	}
	else if (TIMER_ACCELERATION_TOO_OFTEN == wParam)
	{
		m_startAcceleratingAgainBtn->SetEnabled(false);
		TCHAR retryTime[1024] = _T("");
		wsprintf(retryTime, _T("加速过于频繁，请稍后重试(%d%s)"), m_accelerationTooOftenTimer, _T("s"));
		
		m_gameStatusErr->SetVisible(true);
		m_gameStatusErr->SetText(retryTime);
		m_accelerationTooOftenTimer--;

		if (m_accelerationTooOftenTimer < 1)
		{
			m_accelerationTooOftenTimer = 20;
			KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_TOO_OFTEN);

			m_startAcceleratingAgainBtn->SetEnabled(true);
			m_gameStatusErr->SetText(L"");
			m_gameStatusErr->SetVisible(false);
		}
	}

	return 0;
}

void CMainWnd::startPingNodeThread()
{
	if (m_accPingNodeTimer.IsRunning())
	{
		m_accPingNodeTimer.Stop();
	}

	m_accPingNodeTimer.Start(FROM_HERE, base::TimeDelta::FromSeconds(2), base::LambdaClosure([this]()
	{
		std::promise<int> promiseObj;
		std::future<int> futureObj = promiseObj.get_future();
		std::thread th(pingIpAddress, std::ref(promiseObj), base::SysWideToNativeMB(m_accParam.serverIP), "");
		th.detach();

		// 获取ping值
		int tmpDelay = futureObj.get();
	
		//ping不通
		if (tmpDelay == -1)
		{
			tmpDelay = 1000;
		}

		// ping出延迟大于等于100，设置为ping不通
		if (tmpDelay >= 100)
		{
			m_accSuccessTipsLab->SetText(_T("--"));
		}
		else
		{
			m_accSuccessTipsLab->SetText(std::to_wstring(tmpDelay).c_str());
		}
	}));
}

LRESULT CMainWnd::OnTrayMenuClick(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	MenuCmd* pMenuCmd = (MenuCmd*)wParam;
	if (pMenuCmd != NULL)
	{
		//BOOL bChecked = pMenuCmd->bChecked;
		CDuiString sMenuName = pMenuCmd->szName;
		if (sMenuName == _T("exit"))
		{
			exitClient();
		}
		else if (sMenuName == _T("switch_account"))
		{
			OnClickSwichAccount(TNotifyUI());
		}
		else if (sMenuName == _T("open_main_wnd"))
		{
			openMainPanel();
		}
	}
	return 0;
}

LRESULT CMainWnd::OnCheckUpdating(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	switch (lParam)
	{
	case 0:
	{
		//无需更新
		m_updateCheckingWnd->SetVisible(false);
		m_needUpdatingWnd->SetVisible(false);
		m_noNeedUpdateWnd->SetVisible(true);
		break;
	}
	case 1:
	{
		//需要更新
		m_updateCheckingWnd->SetVisible(false);
		m_needUpdatingWnd->SetVisible(true);
		m_noNeedUpdateWnd->SetVisible(false);
		break;
	}
	default:
	{
		m_updateCheckingWnd->SetVisible(false);
		m_needUpdatingWnd->SetVisible(false);
		m_noNeedUpdateWnd->SetVisible(false);
		break;
	}
	}
	return LRESULT();
}

LRESULT CMainWnd::OnSetMainWndNodeLabel(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	wstring* selectedNode = (wstring*)lParam;
	if (*selectedNode == L"")
	{
		//getNodeList();
		if (m_nodeList.size() != 0)
		{
			m_nodeLabel->SetText(m_nodeList[0].severName.c_str());
		}
		else
		{
			m_nodeLabel->SetText(L"--");
		}
	}
	else
	{
		m_nodeLabel->SetText((*selectedNode).c_str());
	}

	return LRESULT();;
}


void CMainWnd::initMainWndData()
{
	//AccelerNetwork_Init();
	VaieeNet_Init();
	setNodeLabel();

	accState = ACCELER_STATE::ACC_NORMAL;
	m_isSwichAccount = false;
	if (IsWindowVisible(m_windowDrawer->GetHWND()))
	{
		m_windowDrawer->ShowWindow(false);
	}

	switchPage(L"acc_normal");
	// test 
	//switchPage(L"acc_success");
	// end test

	m_sliderWnd->setSelectdSpeedMode();

	m_sliderVipWndTimer.Start(FROM_HERE, base::TimeDelta::FromSeconds(2), base::LambdaClosure([this]()
	{
		m_sliderWnd->SwitchPage(_T("tab_VIP"));
		m_moveWindowSpeed = 20;
		showSliderWnd();
	}));

	//::SendMessage(m_hWnd, WM_TIMER, TIMER_ID_000, 0);
	//SetTimer(m_hWnd, TIMER_ID_000, 700, NULL);
}

void CMainWnd::showSliderWnd()
{
	RECT RecMain, RecSlider;
	GetWindowRect(this->GetHWND(), &RecMain);
	GetWindowRect(m_sliderWnd->GetHWND(), &RecSlider);
	int sliderW = RecSlider.right - RecSlider.left;
	int sliderH = RecSlider.bottom - RecSlider.top;

	::SetWindowPos(this->GetHWND(), HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	::SetWindowPos(m_sliderWnd->GetHWND(), HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	if (m_moveWindowSpeed >0)
	{
		MoveWindow(m_sliderWnd->GetHWND(), RecMain.left, RecMain.top + 40, sliderW, sliderH, true);
		m_sliderWnd->ShowWindow(SW_NORMAL);
	}
	windowAnimation();
	//m_moveWndTimer.Start(FROM_HERE, base::TimeDelta::FromMilliseconds(15), base::Bind(&CMainWnd::windowAnimation, base::Unretained(this)));
	::SendMessage(m_hWnd, WM_TIMER, TIMER_ID_001, 0);
	SetTimer(m_hWnd, TIMER_ID_001, 15, NULL);
}

void CMainWnd::windowAnimation()
{
	RECT RecMain, RecSlider;
	GetWindowRect(this->GetHWND(), &RecMain);
	GetWindowRect(m_sliderWnd->GetHWND(), &RecSlider);

	int sliderW = RecSlider.right - RecSlider.left;
	int sliderH = RecSlider.bottom - RecSlider.top;

	if (m_moveWindowSpeed > 0)
	{
		if ((RecSlider.left + m_moveWindowSpeed) >= RecMain.right)
		{
			MoveWindow(m_sliderWnd->GetHWND(), RecMain.right, RecSlider.top, sliderW, sliderH, true);
			m_sliderVipWndTimer.Stop();
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_001);
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_000);
			::SetWindowPos(m_sliderWnd->GetHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
			::SetWindowPos(this->GetHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		}
		else
		{
			MoveWindow(m_sliderWnd->GetHWND(), RecSlider.left + m_moveWindowSpeed, RecSlider.top, sliderW, sliderH, true);
		}
	}
	else
	{
		if ((RecSlider.left + m_moveWindowSpeed) <= RecMain.left)
		{
			m_sliderWnd->ShowWindow(false);
			MoveWindow(m_sliderWnd->GetHWND(), RecMain.left, RecSlider.top, sliderW, sliderH, true);
			::SetWindowPos(m_sliderWnd->GetHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
			::SetWindowPos(this->GetHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
			m_sliderVipWndTimer.Stop();
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_001);
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_000);
		}
		else
		{
			MoveWindow(m_sliderWnd->GetHWND(), RecSlider.left + m_moveWindowSpeed, RecSlider.top, sliderW, sliderH, true);
		}
	}
}

void CMainWnd::setAccelerVpnEvent(const VaieeVpnEvent accEvent)
{
	DCHECK(ThreadsManager::CurrentlyOn(ThreadsManager::UI));
	if (accEvent.isEvent)
	{
		if (accState == ACCELER_STATE::ACC_NORMAL)
		{
			return;
		}
		if (accEvent.fatal)
		{
			install_cert(); // TODO: 正常应该返回13801才重新装证书，暂时只要加速失败，都重新安装

			if (m_accPingNodeTimer.IsRunning())
			{
				m_accPingNodeTimer.Stop();
			}

			if (accState == ACCELER_STATE::ACC_ACCELERATING
				|| accState == ACCELER_STATE::ACC_SUCCESS)
			{
				switchPage(_T("acc_failed_wnd"));
				wstring errorMessege = _T("加速失败，请更换加速模式重新加速");
				if (accState == ACCELER_STATE::ACC_SUCCESS)
				{
					notifyAccStoped();
					//errorMessege = _T("通道异常断开");
				}

				//if (isSwitchaccount) return;
				if (!IsWindowVisible(m_hWnd))
				{
					ShowWindow(SW_NORMAL);
					m_parentWnd->ShowWindow(SW_NORMAL);
				}
				if (m_parentWnd->getIsMinWnd())
				{					
					::SendMessage(m_parentWnd->GetHWND(), WM_SYSCOMMAND, SC_RESTORE, 0);
				}

				//m_windowDrawer->SetPara(false, errorMessege);
				//m_windowDrawer->MotionMove(true);

				if (accEvent.code == 32)
				{
					//加速太频繁，限制用户20s后才能加速
					::SendMessage(m_hWnd, WM_TIMER, TIMER_ACCELERATION_TOO_OFTEN, 0);
					SetTimer(m_hWnd, TIMER_ACCELERATION_TOO_OFTEN, 1000, NULL);

				}
				else
				{
					//std::string ErrorM = getErrorMessage(accEvent.code).c_str();
					//m_gameStatusErr->SetText(base::SysNativeMBToWide(ErrorM).c_str());
					m_gameStatusErr->SetVisible(true);
					m_gameStatusErr->SetText(L"加速失败，请更换加速模式重新加速");
				}

				KillTimer(m_hWnd, TIMER_ACCELERATION_FAIL);
				KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_SUCCESS); // 加速成功后，异常断开，也停止计时器

				if (accState == ACCELER_STATE::ACC_SUCCESS)   //通道异常断开
				{
					
				}
				else
				{
					m_sliderWnd->SwitchPage(_T("tab_acc"));
					m_moveWindowSpeed = 20;
					showSliderWnd();
				}
			}
			else
			{
				switchPage(_T("acc_normal"));
			}
			accState = ACCELER_STATE::ACC_NORMAL;
		}		
		else if (accEvent.name == "ADDROUTED")
		{
			WritePrivateProfileString(L"acc_state", L"acc_success", L"1", util::GetUserConfigPath().c_str());

			KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_FAIL);

			// 确保加速时常每次在加速成功的时候都是从0开始
			m_accelerationSuccessTime = 0;
			::SendMessage(m_hWnd, WM_TIMER, TIMER_ACCELERATION_SUCCESS, 0);
			SetTimer(m_hWnd, TIMER_ACCELERATION_SUCCESS, 1000, NULL);

			int tmpNodeDelay = _wtoi(m_accParam.netDelay.c_str());
			if (tmpNodeDelay == -1 || tmpNodeDelay >= 500)
			{
				m_accSuccessTipsLab->SetText(L"--");
			}
			else
			{
				m_accSuccessTipsLab->SetText(m_accParam.netDelay.c_str());
			}

			startPingNodeThread();

			notifyAccStarted();

			switchPage(_T("acc_success"));
			accState = ACCELER_STATE::ACC_SUCCESS;

			if (IsWindowVisible(m_windowDrawer->GetHWND()))
				m_windowDrawer->MotionMove(false);

			m_accParam.accModeNum = accEvent.mode;

			m_sliderWnd->SwitchPage(_T("tab_acc"));
			m_moveWindowSpeed = -20;
			showSliderWnd();
		}
		else if (accEvent.name == "ACTIVEDISCONNECTED" || accEvent.name == "PASSIVEDISCONNECTED")
		{
			if (m_accPingNodeTimer.IsRunning())
			{
				m_accPingNodeTimer.Stop();
			}

			notifyAccStoped();
			m_moveWindowSpeed = -40;
			showSliderWnd();
			switchPage(_T("acc_normal"));
			accState = ACCELER_STATE::ACC_NORMAL;

			KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_SUCCESS);
			m_accelerationSuccessTime = 0;
		}
	}
}

string CMainWnd::formatTimer(time_t tTime)
{
	struct tm *pTime;
	pTime = gmtime(&tTime);
	char clockTick[80];
	strftime(clockTick, 80, "%H:%M:%S", pTime);

	return clockTick;
}

void CMainWnd::OnClickGameSpeed()
{
	// 判断是否加速成功过
	TCHAR ifAccSuccess[100] = L"";
	GetPrivateProfileString(L"acc_state", L"acc_success", L"", ifAccSuccess, 100, util::GetUserConfigPath().c_str());

	if (lstrcmp(ifAccSuccess, L"") == 0)
	{
		WritePrivateProfileString(L"acc_state", L"acc_success", L"0", util::GetUserConfigPath().c_str());
	}

	// 判断会员是否过期
	if (m_sliderWnd->isUserVipExpired())
	{
		m_sliderWnd->SwitchPage(_T("tab_VIP"));
		switchPage(L"acc_failed_wnd");
		m_gameStatusErr->SetVisible(true);
		m_gameStatusErr->SetText(L"会员已过期，请续费会员后进行加速");
		return;
	}

	int _mode = m_sliderWnd->getSelectedSpeedMode() - 1;
	// 自动模式下，把加速失败时长设置长点
	if (_mode < 0)
	{
		m_accelerationFailedTimer = 150;
	}

	::SendMessage(m_hWnd, WM_TIMER, TIMER_ACCELERATION_FAIL, 0);
	SetTimer(m_hWnd, TIMER_ACCELERATION_FAIL, 700, NULL);

	switchPage(_T("acc_ing"));
	accState = ACCELER_STATE::ACC_ACCELERATING;

	m_speedBtnStatusLab->SetText(L"正在努力加速中...");
	m_moveWindowSpeed = -50;
	showSliderWnd();

	ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CMainWnd::beginGameSpeedThread, base::Unretained(this)));
}

void CMainWnd::OnClickSwichAccount(TNotifyUI & msg)
{
	if (accState == ACCELER_STATE::ACC_SUCCESS)
	{
		//加速中切换账号提示
		m_warningWnd->SetVisible(true);
		m_menuVer->SetVisible(false);
	}
	else
	{
		switchAccoutOperation();
	}
}

void CMainWnd::switchAccoutOperation()
{
	m_menuVer->SetVisible(false);
	m_isSwichAccount = true;

	StopDial();
	VaieeNet_DeInit();

	KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_FAIL);
	KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_SUCCESS);
	m_accelerationSuccessTime = 0;

	ShowWindow(SW_HIDE);
	m_sliderWnd->ShowWindow(SW_HIDE);
	m_windowDrawer->ShowWindow(SW_HIDE);
	m_parentWnd->ShowWindow(SW_HIDE);
	m_communication->showWindow();
	m_warningWnd->SetVisible(false);
}

void CMainWnd::accReturn(UINT uMsg, BOOL& bHandled)
{
	if (accState == ACCELER_STATE::ACC_ACCELERATING)
	{
		switchPage(_T("acc_failed_wnd"));
		if (uMsg == 1)
		{
			m_gameStatusErr->SetVisible(true);
			m_gameStatusErr->SetText(_T("节点获取失败"));
		}
		else if (uMsg == 2)
		{
			m_gameStatusErr->SetVisible(true);
			m_gameStatusErr->SetText(_T("IKEEXT服务启动失败，请重新加速"));
		}
	}
	else
	{
		LOG(0) << "acc return, current acc state: %d", accState;
		switchPage(_T("acc_normal"));
	}
	accState = ACCELER_STATE::ACC_NORMAL;
}

void CMainWnd::serverNodeRouteOperation(vector<NodeServerInfo> nodeVec)
{
	SystemInfo sysInfo;
	std::string dGateway = sysInfo.getDefaultGateway();
	//VLOG(0) << "default getway: " << dGateway;

	if (dGateway == "" || dGateway == "0.0.0.0")
	{
		VLOG(0) << "get default gateway failed";
		dGateway = "192.168.1.1";
	}

	for (auto vNode : nodeVec)
	{
		// 添加路由之前先删除原有的路由
		std::string deleteRouteCmd = "ROUTE DELETE " + vNode.serverIp;
		std::string dRet = call(deleteRouteCmd);
		//VLOG(0) << deleteRouteCmd;

		// 修改路由表，将节点网关指向默认网关，ping不走加速通道
		std::string runCmd = "ROUTE ADD " + vNode.serverIp + " MASK 255.255.255.255 " + dGateway + " METRIC 2 ";
		std::string retstr = call(runCmd);
		//VLOG(0) << runCmd;
	}
}

void CMainWnd::getNodeList(std::string lpServerName)
{
	try
	{
		m_nodeList.clear();
		vector<NodeServerInfo> tmpNodeVec = GetInterfaceLibraryInfo()->getNodeSeverList(lpServerName);

		serverNodeRouteOperation(tmpNodeVec);
		
		// 由于promise和future对象一一绑定，将存储promise对象的vector和存储future对象的vector容量初始化成一样的
		// 每个节点都需要promise和future，故初始化vector容量大小为节点的数量
		vector<future<int>> futureVec(tmpNodeVec.size());
		vector<promise<int>> promiseVec(tmpNodeVec.size());
		
		for (size_t i = 0; i < tmpNodeVec.size(); i++)
		{
			futureVec[i] = promiseVec[i].get_future();
			std::thread th(pingIpAddress, std::ref(promiseVec[i]), tmpNodeVec[i].serverIp, "");
			th.detach();
		}
		
		for (size_t i = 0; i < tmpNodeVec.size(); i++)
		{
			_NodeServerInfo nodeServerInfo;
			nodeServerInfo.severIP = Utf8ToUnicode1(tmpNodeVec[i].serverIp.c_str());
			nodeServerInfo.timeDelay = futureVec[i].get(); // 如果对应线程未执行set_value()时，此处会进行阻塞，直到执行set_value()
			nodeServerInfo.severName = Utf8ToUnicode1(tmpNodeVec[i].serverName.c_str());

			m_nodeList.push_back(nodeServerInfo);
		}
	}
	catch (const std::exception&)
	{
		LOG(ERROR) << "get node list crashed";
	}
}

void CMainWnd::OnClickSpeedSet(TNotifyUI & msg)
{
	if (m_sliderWnd->getCurrentSliderWndName() == _T("tab_acc") && m_moveWindowSpeed > 0)
	{
		m_moveWindowSpeed = -20;
		showSliderWnd();
	}
	else
	{
		m_sliderWnd->SwitchPage(_T("tab_acc"));
		m_moveWindowSpeed = 20;
		showSliderWnd();
	}
}

void CMainWnd::showWindow(LPCTSTR page)
{
	m_moveWindowSpeed = 20;
	showSliderWnd();
}

void CMainWnd::hideWindow()
{
	m_moveWindowSpeed = -20;
	showSliderWnd();
}

void CMainWnd::reacceleration()
{
	switchPage(_T("acc_ing"));
	m_speedBtnStatusLab->SetText(L"正在重新加速...");

	StopDial(); //NOTE：线程异步导致重新加速状态混乱，TODO：待修改
	KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_SUCCESS);
	m_accelerationSuccessTime = 0;
	
	OnClickGameSpeed();
}

void CMainWnd::setSpeedModeLabel(LPCTSTR lpMode)
{
	m_speedModeLabel->SetText(lpMode);
}

void CMainWnd::setNodeLabel()
{
	wstring selectedNode = m_sliderWnd->getSelectNode();
	if (selectedNode == L"")
	{
		ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([this]()
		{
			getNodeList();
		}), base::LambdaClosure([this]()
		{
			if (m_nodeList.size() != 0)
			{
				m_nodeLabel->SetText(m_nodeList[0].severName.c_str());
			}
			else
			{
				m_nodeLabel->SetText(L"--");
			}
		}));
	}
	else
	{
		m_nodeLabel->SetText(selectedNode.c_str());
	}
}

void CMainWnd::beginCheckUpdating()
{
	UpgradeInfo upgradeInfo = GetInterfaceLibraryInfo()->getUpgradeInfo();
	//upgradeInfo.forceUp = 1;
 //   upgradeInfo.latestVersion = "1.0.3";  
 //   upgradeInfo.packageUrl = "http://cdn-pkg.vaiee.com/download/20190830/Installer.exe";
	
	//if (true)
	if (upgradeInfo.latestVersion.compare(g_currentVersion) > 0)
	{
		//需要更新
		m_updateUrl = stringToWstring(upgradeInfo.packageUrl);
		::SendMessage(m_hWnd, WM_UPDATING_MESSAGE, 0, 1);
	}
	else
	{
		//无需更新
		::SendMessage(m_hWnd, WM_UPDATING_MESSAGE, 0, 0);
	}
}

void CMainWnd::stopAccOperation()
{
	if (accState == ACCELER_STATE::ACC_NORMAL) return;

	switchPage(_T("acc_ing"));
	m_speedBtnStatusLab->SetText(L"正在停止加速...");

	StopDial();
	KillTimer(m_pm.GetPaintWindow(), TIMER_ACCELERATION_SUCCESS);
	m_accelerationSuccessTime = 0;
}

void CMainWnd::memberDurationPromptWnd()
{
	MemberInfo* mem = new MemberInfo;
	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([this, mem]()
	{
		*mem = GetInterfaceLibraryInfo()->getMemberInfo();
	}), base::LambdaClosure([this, mem]()
	{
		time_t nowTime;
		nowTime = time(NULL); //获取当前系统时间戳，精确到秒

		wstring createTime = ReadProFile(L"member_tips", L"timestamp", L"", 100, util::GetUserConfigPath().c_str(), false);
		
		int createTimeInt = 0;
		int timeInterval = 0;
	    double hoursInterval = 0;

		if (createTime.size() != 0)
		{
			createTimeInt = _wtoi(createTime.c_str());
			timeInterval = (int)nowTime - createTimeInt;
			hoursInterval = timeInterval / 3600.00;
		}

		// 会员时间不足3天，每次登录超过5个小时弹框提示一次
		if (mem->restDays > 0 && mem->restDays <= 3 && (hoursInterval == 0 || hoursInterval >= 5))
		{
			WriteProFile(L"member_tips", L"almost_expired", L"1", util::GetUserConfigPath().c_str(), false);
			CPayWnd* m_payWindow = new CPayWnd(true);
			if (m_payWindow == NULL)
			{
				return;
			}
			m_payWindow->Create(m_hWnd, _T(""), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);
			m_payWindow->CenterWindow();
			m_payWindow->ShowWindow();
			//记录当前弹窗提示的时间
			time_t nowtime;
			nowtime = time(NULL); //获取当前系统时间戳，精确到秒
			WriteProFile(L"member_tips", L"timestamp", std::to_wstring(nowtime).c_str(), util::GetUserConfigPath().c_str(), false);
		}
		delete mem;
	}));
}

void CMainWnd::updateNodeMsg(GetNodeCallBack func, unsigned long dwUser, std::string lpServerName)
{
	m_nodeCallBack = func;
	m_nodeUser = dwUser;
	std::string *tmpServerName = new string;
	*tmpServerName = lpServerName;
	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([this, tmpServerName]()
	{
		cout << "start fresh nodes" << endl;
		getNodeList(*tmpServerName);
	}), base::LambdaClosure([this, tmpServerName]()
	{
		vector<_NodeServerInfo> vec;
		vec.assign(m_nodeList.begin(), m_nodeList.end());
		m_nodeCallBack(vec, m_nodeUser);

		cout << "allocate nodes, size: " << m_nodeList.size() << endl;

		delete tmpServerName;
	}));
}

std::wstring CMainWnd::getCurrentNodeName()
{
	return m_accParam.currentNodeName;
}

std::wstring CMainWnd::getCurrentNodeIP()
{
	return m_accParam.serverIP;
}

void CMainWnd::stopAccMsg()
{
	stopAccOperation();
}

bool CMainWnd::getMainWndIsMin()
{
	return m_parentWnd->getIsMinWnd();
}

void CMainWnd::switchPage(LPCTSTR pageName)
{
	m_currentTabName = pageName;
	if (m_switchPage)
	{		
		m_switchPage->SelectItem(m_pm.FindControl(pageName));
	}
}

void CMainWnd::exitClient()
{
	VaieeNet_DeInit();
	this->Close();
	m_sliderWnd->Close();
	m_trayIcon.DeleteTrayIcon();
	PostQuitMessage(0L);
}

void CMainWnd::showAccNormalPage()
{
	m_startAcceleratingBtn->SetVisible(true);

	m_gameNameNormal->SetText(m_userDefaultGame.c_str());
	m_gameNameSpeeding->SetText(m_userDefaultGame.c_str());
	m_gameNameErr->SetText(m_userDefaultGame.c_str());
	m_gameNameSuccessLab->SetText(m_userDefaultGame.c_str());
}

void CMainWnd::openMainPanel()
{
	if (m_isSwichAccount)//TODO:判断是否切换账号
	{
		m_communication->showWindow();
	}
	else
	{
		if (m_moveWindowSpeed > 0)
		{
			m_sliderWnd->ShowWindow(SW_NORMAL);
			SetWindowPos(m_sliderWnd->GetHWND(), HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
			SetWindowPos(m_sliderWnd->GetHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		}
		ShowWindow(SW_NORMAL);
		SetWindowPos(this->GetHWND(), HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		SetWindowPos(this->GetHWND(), HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		m_parentWnd->ShowWindow(SW_NORMAL);
		m_parentWnd->setIsMinWnd(false);
	}
}

void CMainWnd::setGameSpeedBtnStatus(int barStatus)
{

}

bool checkIfIKEEXTStarted()
{
	wstring serviceName = L"IKEEXT";

	SC_HANDLE schSCManager;
	// 打开 SCM     
	schSCManager = OpenSCManager(
		NULL,                    // local machine      
		NULL,                    // ServicesActive database      
		SC_MANAGER_ALL_ACCESS);  // full access rights   

	SC_HANDLE hSvc = ::OpenService(schSCManager, serviceName.c_str(),
		SERVICE_CHANGE_CONFIG | SERVICE_START | SERVICE_QUERY_STATUS | SERVICE_STOP);
	
	if (hSvc == NULL)
	{
		LOG(ERROR) << "open service failed, the sc handle is null";

		return false;
	}

	// 获得服务的状态
	SERVICE_STATUS status;
	if (::QueryServiceStatus(hSvc, &status) == FALSE)
	{
		::CloseServiceHandle(hSvc);
		LOG(ERROR) << "query service failed, close service handle";
		return false;
	}

	if (status.dwCurrentState != SERVICE_RUNNING)
	{
		return false;
	}

	return true;
}

void CMainWnd::beginGameSpeedThread()
{
	if (m_sliderWnd->getSelectedSpeedMode() == 1)
	{
		// 加速IKEV2判断IKEEXT服务是否启动
		// 轮询3秒，查看服务是否启动
		int sTimerDur = 0;
		while (sTimerDur < 15)
		{
			if (checkIfIKEEXTStarted())
			{
				sTimerDur = 0;
				break;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(200));
			++sTimerDur;
		}

		// 服务没启动，加速失败
		if (sTimerDur != 0)
		{
			std::string startIKEV = call("net start IKEEXT");
			VLOG(0) << startIKEV;
			::SendMessage(this->GetHWND(), WM_ACC_RETURN, 2, 0);  //1 返回
			return;
		}
	}

	wstring selectedNode = m_sliderWnd->getSelectNode();

	//重新获取节点
	if (m_nodeList.size() == 0)
	{
		getNodeList();
	}
	::SendMessage(m_hWnd, WM_SET_NODE_LABEL_MSG, 0, (LPARAM)selectedNode.c_str());
	//setNodeLabel();

	//获取节点失败
	if (m_nodeList.size() == 0)
	{
		::SendMessage(this->GetHWND(), WM_ACC_RETURN, 1, 0);  //1 返回
		LOG(ERROR) << "get node list failed while begining speeding";
		return;
	}

	wstring protal;
	wstring serverIP = _T("");
	wstring sername = _T("");
	int serverID = 0;
	int timeDelay = 5;
	int hostType = 1;
	if (selectedNode != _T(""))
	{
		for each (_NodeServerInfo var in m_nodeList)
		{
			if (var.severName == (selectedNode))
			{
				serverIP = var.severIP;
				//serverID = var.severID;
				timeDelay = var.timeDelay;
				sername = var.severName;
				break;
			}
		}
	}
	if (serverIP == _T("") && m_nodeList.size() != 0)
	{
		serverIP = m_nodeList[0].severIP;
		//serverID = m_nodeList[0].severID;
		timeDelay = m_nodeList[0].timeDelay;
		sername = m_nodeList[0].severName;
	}

	m_accParam.serverIP = serverIP;
	m_accParam.currentNodeName = sername;

	TCHAR timede[10];
	wsprintf(timede, _T("%d"), timeDelay);
	m_accParam.netDelay = timede;

	// 路由获取
	string routeStr = SqliteManager::getInstance()->retrieveRouteTable();
	appendSmartRoute(routeStr);
	//test
	//_routestr = "0.0.0.0 0.0.0.0 1x35";
	//end test
	
	InterimInfo interimInfo;
	interimInfo = GetInterfaceLibraryInfo()->getInterimInfo();
	std::string userName = interimInfo.uuid;
	std::string userPassword = interimInfo.interim;
	//如果从接口获取不到临时账号和密码，则从本地读取
	if (userName == "" || userPassword == "")
	{
		userName = wstringToString(ReadProFile(m_user.c_str(), L"uuid", L"", 1024, util::GetUserConfigPath().c_str(), false));
		userPassword = wstringToString(ReadProFile(m_user.c_str(), L"interim", L"", 1024, util::GetUserConfigPath().c_str(), false));
	}

	// test
	//userName = "test";
	//userPassword = "test";
	// end test

	m_accParam.speedModeNum = m_sliderWnd->getSelectedSpeedMode();
	int _mode = m_accParam.speedModeNum - 1;

	// test
	//serverIP = L"148.70.133.129";//_T("118.31.124.240");
	//routeStr = "0.0.0.0 0.0.0.0 1x35";
	//std::ifstream inFile("E:\\Work\\AccelerClient\\Release\\backup\\smartRoute.tmp");
	//std::string jwt((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
	//inFile.close();
	//routeStr = jwt;
	// end test

	if (accState == ACCELER_STATE::ACC_ACCELERATING)
	{
		CreateDial(_mode
			, base::SysWideToNativeMB(serverIP).c_str()
			, userName.c_str()
			, userPassword.c_str()
			, routeStr
			, AccelerEventCallBack
			, (unsigned long)this);
	}
	else
	{
		::SendMessage(this->GetHWND(), WM_ACC_RETURN, 1, 0);  //1 返回
		LOG(ERROR) << "current acc state is not accelerating, prohibit dialing";
	}
}

int CMainWnd::getZipFile(const TCHAR *file)
{
	HRSRC hSrc = FindResource(NULL, _T("IDR_ZIPRES"), _T("ZIPRES"));
	if (!hSrc)
	{
		return -1;
	}
	HGLOBAL hGlobal = LoadResource(NULL, hSrc);
	if (!hGlobal)
		return -1;
	LPVOID lpRes = LockResource(hGlobal);
	if (!lpRes)
	{
		FreeResource(hGlobal);
		return -1;
	}
	DWORD dwSize = SizeofResource(NULL, hSrc);


	HZIP hz = OpenZip(lpRes, dwSize, 0);
	ZIPENTRY ze;
	GetZipItem(hz, -1, &ze);
	int num_items = ze.index;
	TCHAR unzip_filename[MAX_PATH];
	for (int i = 0; i < num_items; i++)
	{
		GetZipItem(hz, i, &ze);
		wsprintf(unzip_filename, _T("%s"), ze.name);
		if (lstrcmp(unzip_filename, file) == 0)
		{
			CloseZip(hz);
			FreeResource(hGlobal);
			return 0;
		}
	}

	CloseZip(hz);
	FreeResource(hGlobal);
	return -1;
}

void CMainWnd::loadImageFromMemory(CButtonUI* button, int liGameID)
{
	std::wstring fileName;
	std::wstring iconName = StringPrintf(L"TaskSkin/gamelogo/game_%d.png", liGameID);
	if (getZipFile(iconName.c_str()) == 0) {
		fileName = L"file='" + iconName + L"' dest='21,16,69,64' source='0,0,48,48';";
	}
	else {
		fileName = L"file='TaskSkin\\gameico.png' dest='21,16,69,64' source='0,0,48,48';";
	}
	button->SetNormalImage(fileName.c_str());
}

void CMainWnd::loadImageFromMemory(const std::vector<CButtonUI*>& buttons, int liGameID) 
{
	std::wstring file_name;
	std::wstring icon_name = StringPrintf(L"TaskSkin/gamelogo/game_%d.png", liGameID);
	if (getZipFile(icon_name.c_str()) == 0) 
	{
		file_name = icon_name;
	}
	else 
	{
		file_name = L"file='TaskSkin\\gameico.png';";
	}

	for (auto& button : buttons)
	{
		if (button)
		{
			button->SetNormalImage(file_name.c_str());
		}
	}
}

void CMainWnd::loadButtonResourceComplete(const base::WeakPtr<CButtonUI>& button, int lbGameID, const std::wstring& path, bool success)
{
	if (!button.get()) 
	{
		return;
	}

	if (success)
	{
		auto normal_image = StringPrintf(L"file='%ls' dest='21,16,69,64' source='0,0,48,48';", path.c_str());
		button->SetNormalImage(normal_image.c_str());
	}
	else 
	{
		loadImageFromMemory(button.get(), lbGameID);
	}
}

void CMainWnd::loadButtonsResourceComplete(const std::vector<CButtonUI*>& buttons, int lbGameID, const std::wstring& path, bool success)
{
	std::wstring normal_image;
	if (success) 
	{
		normal_image = StringPrintf(L"file='%ls'", path.c_str());
		for (auto button : buttons)
		{
			if (button)
			{
				button->SetNormalImage(normal_image.c_str());
			}
		}
	}
	else
	{
		loadImageFromMemory(buttons, lbGameID);
	}
}

void CMainWnd::notifyAccStarted()
{
	DCHECK(ThreadsManager::CurrentlyOn(ThreadsManager::UI));
	NotificationService::current()->Notify(NOTIFICATION_ACCELERATE_STARTED
		, NotificationService::AllSources()
		, NotificationDetails());
}

void CMainWnd::notifyAccStoped()
{
	DCHECK(ThreadsManager::CurrentlyOn(ThreadsManager::UI));
	NotificationService::current()->Notify(NOTIFICATION_ACCELERATE_STOPED
		, NotificationService::AllSources()
		, NotificationDetails());
}

void CMainWnd::appendSmartRoute(std::string & smartRoute)
{
	//if (GlobalData::getInstance()->getGameInfoMap().find(m_userDefaultGame) != GlobalData::getInstance()->getGameInfoMap().end())
	//{
	//	const GameInfo gameInfo = GlobalData::getInstance()->getGameInfoMap().find(m_userDefaultGame)->second;
	//	if (gameInfo.serverRoute.find(L"0.0.0.0") != gameInfo.serverRoute.npos)
	//	{
	//		smartRoute.append("\n 0.0.0.0 0.0.0.0 \n");
	//	}
	//}
}
