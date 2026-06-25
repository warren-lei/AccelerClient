#include "stdafx.h"
#include "CSliderWnd.h"
#include "Threads/ThreadsManager.h"
#include "stdafx.h"
#include "CSliderWnd.h"
#include "CLoginWind.h"
#include "util.h"
#include "sqlite/SqliteManager.h"
#include "ProfileWapper.h"

DUI_BEGIN_MESSAGE_MAP(CSliderWnd, WindowImplBase)
DUI_ON_CLICK_CTRNAME(_T("acc_setting_close_btn"), Onclose)
DUI_ON_CLICK_CTRNAME(_T("close_tool_btn"), OnToolclose)
DUI_ON_CLICK_CTRNAME(_T("member_close_btn"), Onclose)
DUI_ON_CLICK_CTRNAME(_T("game_center_close"), Onclose)
DUI_ON_CLICK_CTRNAME(_T("acc_scores_close"), Onclose)
DUI_ON_CLICK_CTRNAME(_T("acc_setting_close_btn"), Onclose)
DUI_ON_CLICK_CTRNAME(_T("server_check_close_btn"), Onclose)
DUI_ON_CLICK_CTRNAME(_T("confirm_btn"), OnAccSetConfirmBtn)
DUI_ON_CLICK_CTRNAME(_T("acc_expir_close"), OnAccExpirClose)
DUI_ON_CLICK_CTRNAME(_T("acc_expir_btn"), OnOpenMember)

DUI_ON_CLICK_CTRNAME(_T("reset_network_btn"), OnResetNetWork)
DUI_ON_CLICK_CTRNAME(_T("reboot_pc"), OnRebootPC)
DUI_ON_CLICK_CTRNAME(_T("online_service"), OnOnlineService)
DUI_ON_CLICK_CTRNAME(_T("member_info_center"), OnVIPCenter)
DUI_ON_CLICK_CTRNAME(_T("open_vip_btn"), OnOpenMember)

DUI_ON_CLICK_CTRNAME(_T("acc_warning_ok"), OnAccWarningOKBtn)
DUI_ON_CLICK_CTRNAME(_T("acc_warning_cancel"), OnAccWarningCloseBtn)
DUI_ON_CLICK_CTRNAME(_T("acc_warning_close"), OnAccWarningCloseBtn)

DUI_END_MESSAGE_MAP()

CSliderWnd::CSliderWnd(AbstractCommunication* communication)
	: m_communication(communication)
	, m_selectedSpeedMode(0)
	, m_selectedSeverZone(0)
	, m_isSelectedAlternativeNode(false)
	, m_isUserVipExpired(false)
{
	m_selectPageName = _T("");
	m_selectedNode = L"";
}


CSliderWnd::~CSliderWnd()
{
}

void CSliderWnd::InitWindow()
{
	m_switchPage = static_cast<CTabLayoutUI*>(m_pm.FindControl(_T("slider_wnd_switch")));
	//工具箱修复成功弹窗
	m_toolSuccessWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("tool_success_wnd")));
	m_toolSuccessTileLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("tool_success_title")));
	m_toolSuccessContentLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("tool_success_text")));
	m_toolSuccessCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("tool_success_close")));
	m_toolSuccessOkBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("tool_success_ok_btn")));
	//工具箱修复失败弹窗
	m_toolFailedWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("tool_failed_wnd")));
	m_toolFailedTileLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("tool_failed_title")));
	m_toolFailedContentLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("tool_failed_text")));
	m_toolFailedCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("tool_failed_close")));
	m_toolFailedOkBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("tool_failed_ok_btn")));
	//工具箱修复过程弹窗
	m_toolPopupWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("toolbox_popup_wnd")));
	m_toolPopupTileLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("toolbox_popup_title")));
	m_toolPopupContentLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("toolbox_popup_text")));
	m_toolPopupCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("toolbox_popup_close")));
	
	//重置网络工具
	m_resetNetworkUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("reset_network_wnd")));
	m_resetNetworkBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("reset_network_btn")));
	m_closeResetNetWnd = static_cast<CButtonUI*>(m_pm.FindControl(_T("reset_net_close")));
	m_shutdownResetNetWnd = static_cast<CButtonUI*>(m_pm.FindControl(_T("reset_net_cancel")));
	//检测系统服务工具
	m_checkServiceBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("system_service_btn")));	
	
	m_endServiceCheckUI_w = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("service_state_w")));
	m_serviceFailedInfo = static_cast<CTextUI*>(m_pm.FindControl(_T("service_info")));
	m_serviceSuccessInfo = static_cast<CTextUI*>(m_pm.FindControl(_T("service_text")));
	m_closeServiceCheck_0 = static_cast<CButtonUI*>(m_pm.FindControl(_T("service_ok_btn")));
	m_closeServiceCheck_1 = static_cast<CButtonUI*>(m_pm.FindControl(_T("service_state_close_1")));
	//安装虚拟网卡工具
	m_installVirtualAdapterBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("install_tap_btn")));
	m_removeVirtualAdapterBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("uninstall_tap_btn")));	
	m_installAdapterFailedUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("install_tap_failed_wnd")));
	m_reinstallAdapterBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("install_tap_failed_ok")));
	m_adapterFailedCloseBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("install_tap_failed_close")));	
	m_adpterFailedCancelBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("install_tap_failed_cancel")));

	//会员中心界面
	m_memberCenterUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("open_member_info")));
	m_accexpirUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("acc_expir_wnd")));
	m_accExpirClose = static_cast<CButtonUI*>(m_pm.FindControl(_T("acc_expir_close")));
	m_accExpirBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("acc_expir_btn")));

	m_stopAccBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("stop_speed_btn")));
	m_cancelAccBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("cancel_acc_btn")));
	m_memText = static_cast<CTextUI*>(m_pm.FindControl(_T("open_mem_remarks")));
	m_memberNameLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("member_account")));
	m_vipExpiryLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("vip_date")));
	m_openGameCenterBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("games_center")));
	m_openMemberCenterBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("member_info_center")));
	m_openOnlineServiceBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("online_service")));

	//加速设置页面
	m_refreshDelayBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("refresh_delay_btn")));//刷新节点列表按钮
	m_nodeAnimation = static_cast<CRingUI*>(m_pm.FindControl(_T("node_animation")));//节点列表
	m_nodeListUI = static_cast<CListUIEx*>(m_pm.FindControl(_T("node_lists")));;//节点列表
	m_refreshAnimationUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("refresh_animation_wnd")));
	m_speedWayUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("speed_way_wnd")));
	m_speedModeUI = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("select_mode_wnd")));
	//m_autoSelectedSpeedMode = static_cast<COptionUI*>(m_pm.FindControl(_T("mode0")));
	m_accWarningWnd = static_cast<CHorizontalLayoutUI*>(m_pm.FindControl(_T("acc_warning_wnd")));
	m_accWarningText = static_cast<CTextUI*>(m_pm.FindControl(_T("acc_warning_text")));
	m_accWarningText->SetText(_T("当前正在加速，更改节点或加速模式将会重新加速，\n点击「确定」重新加速。"));
	m_getNodesFailed = static_cast<CButtonUI*>(m_pm.FindControl(_T("get_nodes_failed")));

	for (int i = 0; i < 5; ++i)
	{
		//初始化5个模式 
		CString modeBtnName;
		modeBtnName.Format(_T("mode%d"), i);
		m_speedMode[i] = static_cast<COptionUI*>(m_pm.FindControl(modeBtnName));
		setSpeedModeToolTips(i);
	}

	m_autoServerOp = static_cast<COptionUI*>(m_pm.FindControl(L"auto_server"));
	m_southEastAsiaServer = static_cast<COptionUI*>(m_pm.FindControl(L"sea_server"));
	m_easAsiaServer = static_cast<COptionUI*>(m_pm.FindControl(L"ea_server"));
	m_northAmericaServer = static_cast<COptionUI*>(m_pm.FindControl(L"na_server"));
	m_europeanServer = static_cast<COptionUI*>(m_pm.FindControl(L"eur_sever"));
	m_alternativeNode = static_cast<COptionUI*>(m_pm.FindControl(L"alternative_node"));

	//m_autoSelectedSpeedMode->SetToolTip(L"自动模式下，小V会自动帮您选择合适的加速模式");

	//m_speedMode[4]->SetVisible(false);//隐藏模式五

    //设置加速模式按钮属性
	//initSpeedModeBtnAttribution();

	//设置会员信息
	//setMemberInfomation();

	m_user = ReadProFile(L"user_data", L"account", L"", 100, util::GetUserConfigPath().c_str(), false);
}

void CSliderWnd::Notify(TNotifyUI& msg)
{
	if (msg.sType == _T("click"))
	{
		if (msg.pSender == m_closeResetNetWnd || msg.pSender == m_shutdownResetNetWnd
			|| msg.pSender == m_closeServiceCheck_0 || msg.pSender == m_closeServiceCheck_1
			|| msg.pSender == m_adapterFailedCloseBtn)
		{
			//按钮恢复
			setToolsButtonStatus(true);
			//UI隐藏
			setToolsWindowStatus(false);
			return;
		}

		if (msg.pSender == m_checkServiceBtn)
		{
			setToolsButtonStatus(false);
			m_toolPopupTileLabel->SetText(L"系统服务检测");
			m_toolPopupContentLabel->SetText(L"正在检测所需系统服务是否开启...");
			m_toolPopupWnd->SetVisible(true);

			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CSliderWnd::beginCheckService, base::Unretained(this)));
			return;
		}

		if (msg.pSender == m_installVirtualAdapterBtn || msg.pSender == m_reinstallAdapterBtn)
		{
			setToolsButtonStatus(false);
			m_toolPopupTileLabel->SetText(L"安装虚拟网卡");
			m_toolPopupContentLabel->SetText(L"正在安装虚拟网卡，请稍等...");
			m_toolPopupWnd->SetVisible(true);

			m_installAdapterFailedUI->SetVisible(false);
	
			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CSliderWnd::beginInstallVirtualAdapter, base::Unretained(this)));
			return;
		}
		if (msg.pSender == m_removeVirtualAdapterBtn)
		{
			beginRemoveVirtualAdapter();
			return;
		}

		if (msg.pSender == m_toolFailedOkBtn || msg.pSender == m_toolFailedCloseBtn)
		{
			m_toolFailedWnd->SetVisible(false);
			setToolsButtonStatus(true);
			return;
		}

		if (msg.pSender == m_cancelAccBtn)
		{
			m_memberCenterUI->SetVisible(false);
			return;
		}

		if (msg.pSender == m_stopAccBtn)
		{
			//停止加速
			if (m_communication->accState == m_communication->ACC_SUCCESS)
			{
				m_communication->stopAccMsg();
			}
			m_memberCenterUI->SetVisible(false);
			return;
		}

		//if (msg.pSender == m_autoSelectedSpeedMode)
		//{
		//	//m_isAutoSpeed = !m_isAutoSpeed;

		//	//initSpeedModeBtnAttribution();
		//	if (m_isAutoSpeed)
		//	{
		//		//自动模式重置对应的配置文件
		//		resetSpeedMode();
		//	}
		//	else
		//	{
		//		//更新以前记录
		//		saveSelectedModeIniFile();
		//	}

		//	setMainWndSpeedMode();

		//	return;
		//}

		for (int i = 0; i < 5; i++)
		{
			if (msg.pSender == m_speedMode[i])
			{
				m_selectedSpeedMode = i;
				saveSelectedModeIniFile();
				setMainWndSpeedMode(); //选择了加速模式立即通知主界面
			}
		}

		if (msg.pSender == m_refreshDelayBtn)
		{
			m_refreshDelayBtn->SetEnabled(false);
			if (m_isSelectedAlternativeNode)
			{
				directConnectNodeSever();
			}
			else
			{
				refreshNodeServer();
			}

			//UINT curSel = m_nodeListUI->GetCurSel();
			//if (m_nodeSeverList.size() > curSel)
			//{
			//	SelectNode = m_nodeSeverList[curSel].severName;
			//}
			//setNodeLabelAttribution(curSel);

			return;
		}

		if (msg.pSender == m_toolSuccessCloseBtn || msg.pSender == m_toolSuccessOkBtn)
		{
			setToolsButtonStatus(true);
			m_toolSuccessWnd->SetVisible(false);
			return;
		}
		
		if (msg.pSender == m_adpterFailedCancelBtn)
		{
			m_installAdapterFailedUI->SetVisible(false);
			setToolsButtonStatus(true);
			return;
		}

		if (msg.pSender == m_southEastAsiaServer)
		{
			m_selectedSeverZone = SOUTH_EAST_ASIA;
			setDnsServerInfo();

			if (m_isSelectedAlternativeNode)
			{
				directConnectNodeSever();
			}
		}
		else if (msg.pSender == m_easAsiaServer)
		{
			m_selectedSeverZone = EAST_ASIA;
			setDnsServerInfo();

			if (m_isSelectedAlternativeNode)
			{
				directConnectNodeSever();
			}
		}
		else if (msg.pSender == m_northAmericaServer)
		{
			m_selectedSeverZone = NORTH_AMERICA;
			setDnsServerInfo();

			if (m_isSelectedAlternativeNode)
			{
				directConnectNodeSever();
			}
		}
		else if (msg.pSender == m_europeanServer)
		{
			m_selectedSeverZone = EUROPEAN;
			setDnsServerInfo();

			if (m_isSelectedAlternativeNode)
			{
				directConnectNodeSever();
			}
		}
		else if (msg.pSender == m_autoServerOp)
		{
			m_selectedSeverZone = AUTO_SERVER;
			setDnsServerInfo();

			if (m_isSelectedAlternativeNode)
			{
				refreshNodeServer();
			}

			m_isSelectedAlternativeNode = false;
			m_alternativeNode->SetEnabled(false);
			m_alternativeNode->Selected(false);

		}

		if (msg.pSender == m_alternativeNode)
		{
			m_isSelectedAlternativeNode = !m_isSelectedAlternativeNode;
			directConnectNodeSever();
			return;
		}
	}
	else if (msg.sType == _T("itemselect"))
	{
		if (msg.pSender == m_nodeListUI)
		{
			try
			{
				//std::lock_guard<std::mutex> lock(m_nodeMutex);

				UINT curSel = m_nodeListUI->GetCurSel();
				if (m_nodeSeverList.size() > 0 && m_nodeSeverList.size() > curSel)
				{
					m_selectedNode = m_nodeSeverList[curSel].severName;
				}
				setNodeLabelAttribution(curSel);
				setMainWndNodeLabel(); //选择了节点立即通知主界面
			}
			catch (const std::exception& e)
			{
				LOG(ERROR) << "select node item crashed: " << e.what();
			}
		}
	}
	
	return WindowImplBase::Notify(msg);
}

LRESULT CSliderWnd::OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;
	PostQuitMessage(0L);
	return 0;
}

LRESULT CSliderWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;
	switch (uMsg)
	{
	case WM_START_SERVICE:
		lRes = OnCheckService(uMsg, wParam, lParam, bHandled);
		break;
	case WM_INSTALL_ADAPTER:
		lRes = OnInstallVirtualAdapter(uMsg, wParam, lParam, bHandled);
		break;
	case WM_SET_MEMBER_INFO:
		lRes = OnSetMemberInfo(uMsg, wParam, lParam, bHandled);
		break;
	default:
		break;
	}
	return WindowImplBase::HandleCustomMessage(uMsg, wParam, lParam, bHandled);
}

LPCTSTR CSliderWnd::GetWindowClassName() const
{
	return _T("Slider Window");
}

CDuiString CSliderWnd::GetSkinFile()
{
	return _T("SlideWnd.xml");
}

void getServerNodeList(vector<_NodeServerInfo> &data, unsigned long dwUser)
{
	CSliderWnd* wnd = (CSliderWnd*)dwUser;
	wnd->setServerNodeList(data);
}

void CSliderWnd::refreshNodeServer()
{
	m_nodeAnimation->SetVisible(true);
	m_nodeListUI->RemoveAll();
	m_nodeServerLabVec.clear();
	m_selectedNode = L"";
	m_getNodesFailed->SetVisible(false);
	m_communication->updateNodeMsg(getServerNodeList, (unsigned long)this);
}

void CSliderWnd::directConnectNodeSever()
{
	m_nodeAnimation->SetVisible(true);
	m_nodeListUI->RemoveAll();
	m_nodeServerLabVec.clear();
	m_selectedNode = L"";
	m_getNodesFailed->SetVisible(false);
	//选择使用备选直连节点，则重新请求节点接口下发备选节点
	if (m_isSelectedAlternativeNode)
	{
		if (m_selectedSeverZone == NORTH_AMERICA)
		{
			m_communication->updateNodeMsg(getServerNodeList, (unsigned long)this, "NA");
		}
		else if (m_selectedSeverZone == EUROPEAN)
		{
			m_communication->updateNodeMsg(getServerNodeList, (unsigned long)this, "EUR");
		}
		else if (m_selectedSeverZone == SOUTH_EAST_ASIA)
		{
			m_communication->updateNodeMsg(getServerNodeList, (unsigned long)this, "SEA");
		}
		else if (m_selectedSeverZone == EAST_ASIA)
		{
			m_communication->updateNodeMsg(getServerNodeList, (unsigned long)this, "EA");
		}
		else
		{
			VLOG(ERROR) << "unknown server name";
		}
	}
	else
	{
		m_communication->updateNodeMsg(getServerNodeList, (unsigned long)this);
	}
}

void CSliderWnd::quickSort(std::vector<_NodeServerInfo>& s, int l, int r)
{
	if (s.size() > 0 && l < r)
	{
		int i = l, j = r;
		_NodeServerInfo x = s[l];
		while (i < j)
		{
			while (i < j && s[j].timeDelay >= x.timeDelay)
				--j;
			if (i < j)
			{
				std::swap(s[i], s[j]);
				i++;
			}

			while (i < j && s[i].timeDelay < x.timeDelay)
				++i;
			if (i < j)
			{
				std::swap(s[j], s[i]);
				j--;
			}
		}
		std::swap(s[i], x);
		quickSort(s, l, i - 1); // 递归调用   
		quickSort(s, i + 1, r);
	}
}

void CSliderWnd::SwitchPage(LPCTSTR pagename)
{
	m_selectPageName = pagename;
	setToolsButtonStatus(true);
	
	m_switchPage->SelectItem(m_pm.FindControl(pagename));

    if (lstrcmp(pagename, _T("tab_acc")) == 0)
	{
		directConnectNodeSever();
		m_accWarningWnd->SetVisible(false);
	}
	else if (lstrcmp(pagename, _T("tab_VIP")) == 0)
	{
		ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CSliderWnd::setMemberInfomation, base::Unretained(this)));
	}
	else if (lstrcmp(pagename, _T("tab_tool")) == 0)
	{
		//m_startServiceCheckUI->SetVisible(false);
		//m_endServiceCheckUI_r->SetVisible(false);
		m_endServiceCheckUI_w->SetVisible(false);
		m_installAdapterFailedUI->SetVisible(false);
		m_resetNetworkUI->SetVisible(false);
	}
}

void CSliderWnd::OnAccExpirClose(TNotifyUI& msg)
{
	m_accexpirUI->SetVisible(false);
}

void CSliderWnd::OnAccExpircBtn(TNotifyUI& msg)
{

}

LRESULT CSliderWnd::OnSetMemberInfo(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	MemberInfo* memInfo = (MemberInfo*)lParam;
	wstring memNameLabel = L"";
	wstring deadlineLabel = L"";
	if (!memInfo->userName.empty())
	{
		memNameLabel = L"您的账号：" + stringToWstring(memInfo->userName);		
	}

	if (!memInfo->deadline.empty())
	{
		deadlineLabel = L"会员有效期至：" + stringToWstring(memInfo->deadline);
	}
	
	if (memInfo->deadline == "0" || memInfo->deadline < memInfo->serverTime)
	{
		m_accexpirUI->SetVisible(true);
		m_isUserVipExpired = true;
	}
	else
	{
		m_accexpirUI->SetVisible(false);
		m_isUserVipExpired = false;
	}

	if (memInfo->restDays > 3)
	{
		WriteProFile(L"member_tips", L"almost_expired", L"0", util::GetUserConfigPath().c_str(), false);
	}

	m_memberNameLabel->SetText(memNameLabel.c_str());
	m_vipExpiryLabel->SetText(deadlineLabel.c_str());
	
	return 0;
}

//会员中心界面会员信息设置
void CSliderWnd::setMemberInfomation()
{
	MemberInfo memInfo = GetInterfaceLibraryInfo()->getMemberInfo();
	::SendMessage(m_hWnd, WM_SET_MEMBER_INFO, 0, (LPARAM)&memInfo);
}

void CSliderWnd::OnToolclose(TNotifyUI& msg)
{
	if (m_communication != NULL)
		m_communication->hideWindow();
}

void CSliderWnd::Onclose(TNotifyUI& msg)
{
	if (m_communication != NULL)
		m_communication->hideWindow();
}

//工具箱按钮功能设置
void CSliderWnd::setToolsButtonStatus(bool isEnble)
{
	m_resetNetworkBtn->SetEnabled(isEnble);
	m_checkServiceBtn->SetEnabled(isEnble);
	m_installVirtualAdapterBtn->SetEnabled(isEnble);
	m_removeVirtualAdapterBtn->SetEnabled(isEnble);
}

//工具箱弹窗界面功能设置
void CSliderWnd::setToolsWindowStatus(bool isEnble)
{
	m_resetNetworkUI->SetVisible(isEnble);
	//m_startServiceCheckUI->SetVisible(isEnble);
	//m_endServiceCheckUI_r->SetVisible(isEnble);
	m_endServiceCheckUI_w->SetVisible(isEnble);
	m_installAdapterFailedUI->SetVisible(isEnble);
}

//安装虚拟网卡
void CSliderWnd::beginInstallVirtualAdapter()
{
	int installStatusCode = install_tap_driver();
	::SendMessage(m_hWnd, WM_INSTALL_ADAPTER, 0, (LPARAM)installStatusCode);
}

void CSliderWnd::beginRemoveVirtualAdapter()
{
	setToolsButtonStatus(false);
	m_toolPopupTileLabel->SetText(L"卸载虚拟网卡");
	m_toolPopupContentLabel->SetText(L"正在卸载虚拟网卡，请稍等...");
	m_toolPopupWnd->SetVisible(true);

	m_installAdapterFailedUI->SetVisible(false);

	int* result = new int;
	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([result]() 
	{
		*result = remove_tap_driver();
	}), base::LambdaClosure([this, result]() 
	{
		m_toolPopupWnd->SetVisible(false);
		if (*result == 1)
		{
			//m_endServiceCheckUI_r->SetVisible(true);
			//m_serviceSuccessInfo->SetText(_T("温馨提示：虚拟网卡卸载成功！"));
			setToolBoxPopUpWnd(L"卸载虚拟网卡", L"温馨提示：虚拟网卡卸载成功！");
		}
		else
		{
			//m_virtual_failed_text->SetText(_T("温馨提示：虚拟网卡卸载失败！"));
			setToolBoxPopUpWnd(L"卸载虚拟网卡", L"温馨提示：虚拟网卡卸载失败！", false);
		}
		delete result;
	}));
}

void CSliderWnd::OnAccSetConfirmBtn(TNotifyUI& msg)
{
	//if (true) // test code
	if (m_communication->accState == m_communication->ACC_SUCCESS)
	{
		//m_accWarningWnd->SetVisible(true); //加速过程中修改加速参数提示框
		//return;
	}
	if (m_communication != NULL) m_communication->hideWindow();

	//setMainWndSpeedMode();
	//setMainWndNodeLabel();
}

void CSliderWnd::setMainWndNodeLabel()
{
	if (m_communication)
	{
		m_communication->setNodeLabel();
	}
}

void CSliderWnd::setSpeedModeToolTips(int modeNumber)
{
	wstring toolTips;
	switch (modeNumber)
	{
	case 0:
	{
		toolTips = L"自动模式下，小V会自动帮您选择合适的加速模式";
		m_speedMode[0]->SetToolTip(toolTips.c_str());
		break;
	}
	case 1:
	{
		toolTips = L"IKEV2加速模式，速度快，穿透能力强，推荐此模式";
		m_speedMode[1]->SetToolTip(toolTips.c_str());
		break;
	}
	case 2:
	{
		toolTips = L"L2TP加速模式，连接、挂断速度快，要求防火墙支持，第一次使用会修正注册表（重启电脑后生效）";
		m_speedMode[2]->SetToolTip(toolTips.c_str());
		break;
	}
	case 3:
	{
		toolTips = L"PPTP加速模式，穿透能力强，有一定防网络闪断能力";
		m_speedMode[3]->SetToolTip(toolTips.c_str());
		break;
	}
	case 4:
	{
		toolTips = L"OpenVPN加速模式，穿透能力强，第一次使用需要安装虚拟网卡，推荐此模式";
		m_speedMode[4]->SetToolTip(toolTips.c_str());
		break;
	}
	default:
		break;
	}
}

void CSliderWnd::setMainWndSpeedMode()
{
	switch (m_selectedSpeedMode)
	{
	case 0:
		m_communication->setSpeedModeLabel(L"自动模式");
		break;
	case 1:
		m_communication->setSpeedModeLabel(L"模式一");
		break;
	case 2:
		m_communication->setSpeedModeLabel(L"模式二");
		break;
	case 3:
		m_communication->setSpeedModeLabel(L"模式三");
		break;
	case 4:
		m_communication->setSpeedModeLabel(L"模式四");
		break;
	default:
		LOG(ERROR) << "selected speed mode is illegal: " << m_selectedSpeedMode;
		m_communication->setSpeedModeLabel(L"自动模式");
		break;
	}
}

//选择节点分区
void CSliderWnd::selectNodesPartition()
{
}

//选择加速方式分区
void CSliderWnd::selectSpeedWayPartition()
{
}

//选择加速模式分区
void CSliderWnd::selectSpeedModePartition()
{
}

//TODO
void CSliderWnd::setSpeedPageAttribution(RECT& re, LPCTSTR btnImage)
{
	//TODO
	//m_selectNodePartitionBtn->SetPos(re);
	//m_selectNodePartitionBtn->SetNormalImage(btnImage);
}

//初始化加速模式按钮的属性
void CSliderWnd::initSpeedModeBtnAttribution()
{
	//if (m_isAutoSpeed)
	//{
	//	TCHAR selectBkImage[1024] = _T("file='TaskSkin\\option_selected.png' dest='0,0,18,18'");
	//	TCHAR modeNormalImage[1024] = _T("file='TaskSkin\\option_normal.png' dest='0,0,18,18'");
	//	TCHAR modeSelectedImage[1024] = _T("file='TaskSkin\\option_normal.png' dest='0,0,18,18'");
	//	DWORD modeTextColor = 0xFF666666;

	//	setSpeedModeImage(selectBkImage, modeNormalImage, modeSelectedImage, modeTextColor);
	//}
	//else
	//{
	//	TCHAR selectBkImage[1024] = _T("file='TaskSkin\\option_normal.png' dest='0,0,18,18'");
	//	TCHAR modeNormalImage[1024] = _T("file='TaskSkin\\option_normal.png' dest='0,0,18,18'");
	//	TCHAR modeSelectedImage[1024] = _T("file='TaskSkin\\option_selected.png' dest='0,0,18,18'");
	//	DWORD modeTextColor = 0xFF666666;

	//	if (m_selectedSpeedMode > 0 && m_selectedSpeedMode <= 4)
	//	{
	//		m_speedMode[m_selectedSpeedMode - 1]->Selected(true);
	//	}
	//	else
	//	{
	//		//设置模式四
	//		m_speedMode[3]->Selected(true);
	//		m_selectedSpeedMode = 4;
	//	}
	//	setSpeedModeImage(selectBkImage, modeNormalImage, modeSelectedImage, modeTextColor, false);
	//}
}

//设置加速模式复选框背景图片等属性
void CSliderWnd::setSpeedModeImage(LPCTSTR selectBkImage, LPCTSTR btnNormalImage, LPCTSTR btnSelectedImage, DWORD textColor, bool isSelected)
{
	for (int i = 0; i < 5; i++)
	{
		//m_speedMode[i]->SetEnabled(!isSelected);
		m_speedMode[i]->SetTextColor(textColor);
		m_speedMode[i]->SetSelectedTextColor(textColor);
		m_speedMode[i]->SetSelectedImage(btnSelectedImage);
		m_speedMode[i]->SetNormalImage(btnNormalImage);
	}
}

void CSliderWnd::setServerNodeList(std::vector<_NodeServerInfo>& nodeSeverList)
{
	try
	{
		//std::lock_guard<std::mutex> lock(m_nodeMutex);
		if (nodeSeverList.size() != 0)
		{
			m_nodeSeverList = nodeSeverList;
		}
		
		if (m_nodeSeverList.size() == 0)
		{
			VLOG(ERROR) << "node server is empty";
			m_nodeAnimation->SetVisible(false);
			m_getNodesFailed->SetVisible(true);
			m_nodeListUI->RemoveAll();
			m_nodeServerLabVec.clear();
			m_refreshDelayBtn->SetEnabled();
			return;
		}

		m_getNodesFailed->SetVisible(false);
		
		//按照节点延迟从低到高排序
		quickSort(m_nodeSeverList, 0, m_nodeSeverList.size() - 1);

		m_nodeAnimation->SetVisible(false);
		m_nodeListUI->RemoveAll();
		m_nodeServerLabVec.clear();

		int nIndex = 0;
		nIndex = m_nodeListUI->GetCount();

		//只展示4个延迟最低节点
		size_t nodeSize = m_nodeSeverList.size();
		(nodeSize > 4) ? (nodeSize = 4) : (true);
		cout << "nodeSize:" << nodeSize << endl;

		for (size_t i = 0; i < nodeSize; i++)
		{
			cout << "node size:" << m_nodeSeverList.size() << endl;
			std::vector<CLabelUI*> nodeServerVec;

			nIndex = m_nodeListUI->GetCount();
			m_nodeListUI->InsertItem(nIndex, 24);

			CLabelUI *pTextUI1 = new CLabelUI;
			if (m_nodeSeverList[i].severName.size() != 0)
			{
				pTextUI1->SetText(m_nodeSeverList[i].severName.c_str());//节点名称
			}
			else
			{
				pTextUI1->SetText(L"--");//节点名称
			}

			pTextUI1->SetFixedHeight(24);
			pTextUI1->SetAutoCalcWidth(true);
			pTextUI1->SetTextColor(0xFF666666);
			pTextUI1->SetFont(9);
			nodeServerVec.push_back(pTextUI1);

			RECT rc;
			rc.left = 38;
			rc.top = 3;
			rc.right = 0;
			rc.bottom = 0;
			pTextUI1->SetTextPadding(rc);
			pTextUI1->SetAttribute(_T("align"), _T("left"));
			m_nodeListUI->SetItemData(nIndex, 0, pTextUI1);

			CLabelUI *pTextUI2 = new CLabelUI;
			if (m_nodeSeverList[i].timeDelay >= 500 || m_nodeSeverList[i].timeDelay < 0)
			{
				pTextUI2->SetText(_T("--"));
				pTextUI2->SetTextColor(0xFFFF495F);
			}
			else
			{
				// ping出小于1ms延迟的节点，显示为1ms
				if (m_nodeSeverList[i].timeDelay < 1)
				{
					m_nodeSeverList[i].timeDelay = 1;
				}
				TCHAR tmpDelay[20];
				wsprintf(tmpDelay, _T("%d ms"), m_nodeSeverList[i].timeDelay);
				pTextUI2->SetText(tmpDelay);//延迟
				pTextUI2->SetTextColor(0xFF666666);
			}

			pTextUI2->SetFixedHeight(24);
			pTextUI2->SetFixedWidth(86);
			pTextUI2->SetFont(9);
			pTextUI2->SetAttribute(_T("align"), _T("left"));
			m_nodeListUI->SetItemData(nIndex, 1, pTextUI2);
			nodeServerVec.push_back(pTextUI2);

			CLabelUI *pTextUI3 = new CLabelUI;

			if (m_nodeSeverList[i].timeDelay >= 500 || m_nodeSeverList[i].timeDelay < 0)
			{
				pTextUI3->SetText(_T("100%"));//丢包率
				pTextUI3->SetTextColor(0xFFFF495F);
			}
			else
			{
				pTextUI3->SetText(_T("0%"));//丢包率
				pTextUI3->SetTextColor(0xFF666666);
			}

			pTextUI3->SetFixedHeight(24);
			pTextUI3->SetFixedWidth(74);
			pTextUI3->SetFont(9);
			pTextUI3->SetAttribute(_T("align"), _T("center"));
			m_nodeListUI->SetItemData(nIndex, 2, pTextUI3);

			nodeServerVec.push_back(pTextUI3);
			m_nodeServerLabVec.push_back(nodeServerVec);
		}

		//加速的时候显示加速节点
		if (m_communication->accState == m_communication->ACC_SUCCESS)
		{
			int nodeIndex = 0;
			std::wstring nodeName = m_communication->getCurrentNodeName();
			for (size_t i = 0; i < m_nodeSeverList.size(); i++)
			{
				if (m_nodeSeverList[i].severName == nodeName)
				{
					nodeIndex = i;
					break;
				}
			}
			m_nodeListUI->SelectItem(nodeIndex, true);
		}
		else
		{
			m_nodeListUI->SelectItem(0, true);//默认选择第一个节点
		}

		m_refreshDelayBtn->SetEnabled();

	}
	catch (const std::exception&)
	{
		LOG(ERROR) << "set node server crashed";
	}
}

void CSliderWnd::setNodeLabelAttribution(int dwIndex)
{
	for (UINT i = 0; i < m_nodeServerLabVec.size(); i++)
	{
		if (i == dwIndex)
		{
			for (UINT j = 0; j < m_nodeServerLabVec[i].size(); j++)
			{
				m_nodeServerLabVec[i][j]->SetTextColor(0xFF0198F9);//set selected text color
			}
		}
		else
		{
			for (UINT j = 0; j < m_nodeServerLabVec[i].size(); j++)
			{
				m_nodeServerLabVec[i][j]->SetTextColor(0xFF666666);//set normal text color
			}
		}
	}
}

int CSliderWnd::getSelectedSpeedMode()
{
	return m_selectedSpeedMode;
}

void CSliderWnd::saveSelectedModeIniFile()
{
	TCHAR  tmpMode[100] = _T("");

	TCHAR iniPath[1024] = _T("");
	wsprintf(iniPath, _T("%s"), util::GetUserConfigPath().c_str());
	_itow(m_selectedSpeedMode, tmpMode, 10);
	WriteProFile(m_user.c_str(), _T("speed_mode"), tmpMode, iniPath, false);
}

void CSliderWnd::resetSpeedMode()
{
	WriteProFile(m_user.c_str(), _T("speed_mode"), _T("0"), util::GetUserConfigPath().c_str(), false);
}

void CSliderWnd::setDnsServerInfo()
{
	//区服信息
	const char* serverZone[] = { "AUTO", "SEA", "EA", "NA", "EUR" };

	string serverStr;

	// m_selectedSeverZone 为0，将serverStr置为""
	if (m_selectedSeverZone > 0 && m_selectedSeverZone < 5)
	{
	    serverStr = serverZone[m_selectedSeverZone];
	}
	else
	{
		VLOG(ERROR) << "selected server zone: " << m_selectedSeverZone;
		serverStr = "";
	}

	DnsServerInfo* dnsInfo = new DnsServerInfo;
	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([&, dnsInfo, serverStr]()
	{
		*dnsInfo = GetInterfaceLibraryInfo()->getDnsServer(serverStr);
	}), base::LambdaClosure([&, dnsInfo]()
	{
		if (dnsInfo->forward == 1)
		{
			m_alternativeNode->SetEnabled();
		}
		WritePrivateProfileString(L"dns_server", L"dns", base::SysNativeMBToWide(dnsInfo->dns).c_str(), util::GetUserConfigPath().c_str());
	}));
}

void CSliderWnd::setSelectdSpeedMode()  //用户习惯--加速模式
{
	std::wstring sMode = ReadProFile(m_user.c_str(), _T("speed_mode"), _T(""), 100, util::GetUserConfigPath().c_str(), false);
	int speedModeInt = _wtoi(sMode.c_str());

	m_speedMode[speedModeInt]->Selected(true);
	m_selectedSpeedMode = speedModeInt;

	//initSpeedModeBtnAttribution();
	setMainWndSpeedMode();
}

void CSliderWnd::setToolBoxPopUpWnd(LPCTSTR lpTitle, LPCTSTR lpContent, bool isSuccessWnd)
{
	if (isSuccessWnd)
	{
		m_toolPopupWnd->SetVisible(false);
		m_toolFailedWnd->SetVisible(false);
		m_toolSuccessWnd->SetVisible(true);
		m_toolSuccessTileLabel->SetText(lpTitle);
		m_toolSuccessContentLabel->SetText(lpContent);
	}
	else
	{
		m_toolPopupWnd->SetVisible(false);
		m_toolSuccessWnd->SetVisible(false);
		m_toolFailedWnd->SetVisible(true);
		m_toolFailedTileLabel->SetText(lpTitle);
		m_toolFailedContentLabel->SetText(lpContent);
	}
}

//工具箱：重置网络
void CSliderWnd::OnResetNetWork(TNotifyUI & msg)
{
	WinExec("NETSH INT IP RESET", SW_HIDE);
	WinExec("NETSH WINHTTP RESET PROXY", SW_HIDE);
	WinExec("IPCONFIG /FLUSHDNS", SW_HIDE);

	setToolsButtonStatus(false);
	m_resetNetworkUI->SetVisible(true);
}

//重置网络：重启电脑
void CSliderWnd::OnRebootPC(TNotifyUI & msg)
{
	TOKEN_PRIVILEGES tp;
	HANDLE hToken;
	LUID luid;
	LPTSTR MachineName = NULL;
	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &hToken))
	{
		return;
	}
	if (!LookupPrivilegeValue(MachineName, SE_SHUTDOWN_NAME, &luid))
	{
		return;
	}
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), NULL, NULL);
	ExitWindowsEx(EWX_REBOOT, EWX_FORCE);
	Close(IDOK);

	Sleep(500);
	//此处待添加停止加速的事件
	PostQuitMessage(0L);

	return;
}

//会员中心：打开客服中心
void CSliderWnd::OnOnlineService(TNotifyUI & msg)
{
	//ShellExecute(NULL, _T("open"), _T("https://jq.qq.com/?_wv=1027&k=5F5iJ4j"), NULL, NULL, SW_SHOWNORMAL);
	QQWechatWnd* qqwechatWnd = new QQWechatWnd();
	if (qqwechatWnd == NULL)
	{
		return;
	}

	qqwechatWnd->Create(m_hWnd, _T(""), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);
	qqwechatWnd->CenterWindow();
	qqwechatWnd->ShowWindow();
	// TODO: 内存泄漏问题
}

//会员信息界面：打开会员中心
void CSliderWnd::OnVIPCenter(TNotifyUI & msg)
{
	ShellExecute(NULL, _T("open"), _T("https://www.vaiee.com"), NULL, NULL, SW_SHOWNORMAL);
}

//会员信息界面：开通会员
void CSliderWnd::OnOpenMember(TNotifyUI & msg)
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

/*********************/
/* 手动安装虚拟网卡：
/* -1 网卡安装失败
/* 0 网卡安装成功
/* 1 网卡已经安装
/********************/
LRESULT CSliderWnd::OnInstallVirtualAdapter(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	int installStatusCode = lParam;
	//m_startServiceCheckUI->SetVisible(false);

	//installStatusCode = -1;//test code
	if (-1 == installStatusCode)
	{
		m_installAdapterFailedUI->SetVisible(true);
		m_reinstallAdapterBtn->SetVisible(true);
		m_toolPopupWnd->SetVisible(false);
		m_reinstallAdapterBtn->SetEnabled(true);
	}
	else if (0 == installStatusCode)
	{
		//m_endServiceCheckUI_r->SetVisible(true);
		//m_serviceSuccessInfo->SetText(_T("温馨提示：虚拟网卡安装成功！"));
		setToolBoxPopUpWnd(L"安装虚拟网卡", L"温馨提示：虚拟网卡安装成功！");
	}
	else
	{
		//m_endServiceCheckUI_r->SetVisible(true);
		//m_serviceSuccessInfo->SetText(_T("温馨提示：虚拟网卡已经安装！"));
		setToolBoxPopUpWnd(L"安装虚拟网卡", L"温馨提示：虚拟网卡已经安装！");
	}
	bHandled = true;
	return 0;
}


//系统服务支持检测界面操作相关
LRESULT CSliderWnd::OnCheckService(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	TCHAR *tmp = (TCHAR*)lParam;
	if (lstrlen(tmp) < 5)
	{
		//m_serviceSuccessInfo->SetText(_T("温馨提示：加速所需的系统服务已全部开启"));
		//m_startServiceCheckUI->SetVisible(false);
		//m_endServiceCheckUI_r->SetVisible(true);
		setToolBoxPopUpWnd(L"系统服务检测", L"温馨提示：系统服务全部正常开启！");
	}
	else
	{
		m_serviceFailedInfo->SetText((TCHAR*)lParam);
		//m_startServiceCheckUI->SetVisible(false);
		m_toolPopupWnd->SetVisible(false);
		m_endServiceCheckUI_w->SetVisible(true);
	}

	m_resetNetworkBtn->SetEnabled(true);
	m_checkServiceBtn->SetEnabled(true);
	bHandled = true;
	return 0;
}

//工具箱：系统服务检测
void CSliderWnd::beginCheckService()
{
	vector<tstring> szServiceNames_w;
	vector<tstring> szServiceNames;
	vector<tstring> szServiceFullNames;
	szServiceNames.push_back(_T("PolicyAgent"));
	szServiceNames.push_back(_T("IKEEXT"));
	szServiceNames.push_back(_T("EventLog"));
	szServiceNames.push_back(_T("SstpSvc"));
	szServiceNames.push_back(_T("TapiSrv"));
	szServiceNames.push_back(_T("RasMan"));
	szServiceNames.push_back(_T("RasAuto"));
	szServiceNames.push_back(_T("FDResPub"));
	szServiceNames.push_back(_T("SSDPSRV"));
	szServiceNames.push_back(_T("upnphost"));
	szServiceNames.push_back(_T("Netman"));
	szServiceNames.push_back(_T("Dhcp"));

	szServiceFullNames.push_back(_T("IPsec Policy Agent"));
	szServiceFullNames.push_back(_T("IKE and AuthIP IPsec Keying Modules"));
	szServiceFullNames.push_back(_T("Windows Event Log"));
	szServiceFullNames.push_back(_T("Secure Socket Tunneling Protocol Service"));
	szServiceFullNames.push_back(_T("Telephony"));
	szServiceFullNames.push_back(_T("Remote Access Connection Manager"));
	szServiceFullNames.push_back(_T("Remote Access Auto Connection Manager"));
	szServiceFullNames.push_back(_T("Function Discovery Resource Publication"));
	szServiceFullNames.push_back(_T("SSDP Discovery"));
	szServiceFullNames.push_back(_T("UPnP Device Host"));
	szServiceFullNames.push_back(_T("Network Connections"));
	szServiceFullNames.push_back(_T("DHCP Client"));

	SC_HANDLE schSCManager;
	// 打开 SCM     
	schSCManager = OpenSCManager(
		NULL,                    // local machine      
		NULL,                    // ServicesActive database      
		SC_MANAGER_ALL_ACCESS);  // full access rights   

	for (size_t i = 0; i < szServiceFullNames.size(); i++)
	{
		int iret = startNeededService(schSCManager, szServiceNames.at(i).c_str());
		if (iret != 1 && iret != 2)
		{
			szServiceNames_w.push_back(szServiceFullNames.at(i).c_str());
		}
	}
	Sleep(1000);

	//szServiceNames_w.push_back(_T("DHCP Client"));//test code
	if (szServiceNames_w.size() == 0)
	{
		TCHAR statementdata[10] = _T("");
		::SendMessage(m_hWnd, WM_START_SERVICE, 0, (UINT)statementdata);
	}
	else
	{
		TCHAR statementdata[1024] = _T("");
		lstrcat(statementdata, _T("检测到以下系统服务未开启{n}{y 30}"));
		for (size_t i = 0; i < szServiceNames_w.size(); i++)
		{
			if (i > 3)
			{
				break;
			}
			TCHAR infodata[100] = _T("");
			wsprintf(infodata, _T("• %s{n}{y 20}"), szServiceNames_w.at(i).c_str());
			lstrcat(statementdata, infodata);
		}
		lstrcat(statementdata, _T("{n}{y 10}"));
		lstrcat(statementdata, _T("为了确保最优的加速体验，请手动开启服务{n}{y 20}"));
		lstrcat(statementdata, _T("或者联系客服{n}{y 20}"));

		::SendMessage(m_hWnd, WM_START_SERVICE, 0, (UINT)statementdata);
	}
}

//系统服务检测：开启必要的服务
int CSliderWnd::startNeededService(SC_HANDLE hSC, LPCTSTR szServiceName)
{
	// 打开www服务。
	SC_HANDLE hSvc = ::OpenService(hSC, szServiceName,
		SERVICE_CHANGE_CONFIG | SERVICE_START | SERVICE_QUERY_STATUS | SERVICE_STOP);
	if (hSvc == NULL)
	{
		LOG(ERROR) << "open service failed, the sc handle is null";
		return 0;
	}
	// 获得服务的状态
	SERVICE_STATUS status;
	if (::QueryServiceStatus(hSvc, &status) == FALSE)
	{
		::CloseServiceHandle(hSvc);
		LOG(ERROR) << "query service failed, close service handle";
		return 0;
	}

	if (status.dwCurrentState == SERVICE_STOPPED)
	{
		// 启动服务
		BOOL bRet = ChangeServiceConfig(
			hSvc,        // handle of service     
			SERVICE_NO_CHANGE, // service type: no change     
			SERVICE_AUTO_START,  // service start type     --  将服务的启动类型设置为自动启动  
			SERVICE_NO_CHANGE, // error control: no change     
			NULL,              // binary path: no change     
			NULL,              // load order group: no change     
			NULL,              // tag ID: no change     
			NULL,              // dependencies: no change     
			NULL,              // account name: no change     
			NULL,              // password: no change     
			NULL);

		if (!bRet)            // display name: no change    
		{
			::CloseServiceHandle(hSvc);
			return 0;
		}
		else
		{
			;
		}

		if (::StartService(hSvc, NULL, NULL) == FALSE)
		{
			::CloseServiceHandle(hSvc);
			return 0;
		}
		// 等待服务启动
		while (::QueryServiceStatus(hSvc, &status))
		{
			::Sleep(status.dwWaitHint);
			if (status.dwCurrentState == SERVICE_RUNNING)
			{
				printf("%ls  开启成功 \r\n", szServiceName);
				::CloseServiceHandle(hSvc);
				return 1;
			}
		}
	}
	else
	{
		printf("%ls  已经开启  \r\n ", szServiceName);
		return 2;
	}

	::CloseServiceHandle(hSvc);
	return 0;
}

void CSliderWnd::OnAccWarningCloseBtn(TNotifyUI& msg)
{
	m_accWarningWnd->SetVisible(false);
}

void CSliderWnd::OnAccWarningOKBtn(TNotifyUI& msg)
{
	if (m_communication != NULL)
		m_communication->reacceleration();
	m_accWarningWnd->SetVisible(false);
}

std::wstring CSliderWnd::getCurrentSliderWndName()
{
	return m_selectPageName;
};

bool CSliderWnd::isUserVipExpired()
{
	return m_isUserVipExpired;
}