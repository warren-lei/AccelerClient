#pragma once
#include <algorithm>
#include <stdlib.h>
#include <fstream>

#include "UserMSG.h"
#include "GlobalData.h"
#include "AbstractCommunication.h"
#include "ListEx.h"
#include "CRingUI.h"
#include "base/timer.h"
#include "CPayWnd.h"
#include "QQWechatWnd.h"

class AbstractCommunication;
void getServerNodeList(vector<_NodeServerInfo> &data, unsigned long dwUser);

#define NORMAL_SHOW 0
#define SEARCH_SHOW 1

class CSliderWnd : public WindowImplBase
{
public:
	CSliderWnd(AbstractCommunication* communication);
	~CSliderWnd();

	void Notify(TNotifyUI& msg);
	void InitWindow();

	LRESULT OnSetMemberInfo(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnInstallVirtualAdapter(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);//安装虚拟网卡UI事件
	LRESULT OnCheckService(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);//检测系统服务UI事件
	LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	LPCTSTR GetWindowClassName() const;
	CDuiString GetSkinFile();

	void SwitchPage(LPCTSTR pagename);
	wstring getSelectNode() { return m_selectedNode; }
	//会员信息设置
	void setMemberInfomation();
	void OnAccExpirClose(TNotifyUI& msg);
	void OnAccExpircBtn(TNotifyUI& msg);

	//工具箱相关功能
	void beginCheckService();
	int startNeededService(SC_HANDLE hSC, LPCTSTR szServiceName);
	void setToolsButtonStatus(bool isEnble);
	void setToolsWindowStatus(bool isEnble);
	void beginInstallVirtualAdapter();
	void beginRemoveVirtualAdapter();
	void setToolBoxPopUpWnd(LPCTSTR lpTitle, LPCTSTR lpContent, bool isSuccessWnd = true);

	//加速设置相关功能
	void selectNodesPartition();//选择节点分区
	void selectSpeedWayPartition();//选择加速方式分区
	void selectSpeedModePartition();//选择加速模式分区
	void setSpeedPageAttribution(RECT& re, LPCTSTR btnImage);//设置加速页面属性
	void initSpeedModeBtnAttribution();//初始化加速模式按钮的属性
	void setSpeedModeImage(LPCTSTR selectBkImage, LPCTSTR btnNormalImage, LPCTSTR btnSelectedImage, DWORD textColor, bool isSelected = true);
	void setServerNodeList(std::vector<_NodeServerInfo>& nodeSeverList);//设置加速节点信息
	void setNodeLabelAttribution(int dwIndex);
	int getSelectedSpeedMode();//返回加速模式--0：自动    1：模式一  2：模式二  3：模式三  4：模式四 
	void saveSelectedModeIniFile();//保存选择的加速模式
	void setSelectdSpeedMode();//加载上次保存的加速模式

	void setMainWndSpeedMode();
	void setMainWndNodeLabel();
	void setSpeedModeToolTips(int modeNumber);
	void quickSort(std::vector<_NodeServerInfo>& s, int l, int r);

	//设置用户加速模式
	void resetSpeedMode();
	void setDnsServerInfo();
	void refreshNodeServer();
	void directConnectNodeSever(); //获取服务器直接节点
	std::wstring getCurrentSliderWndName();
	bool isUserVipExpired(); // 用户会员是否过期

private:
	RECT rcClient;
	CTabLayoutUI* m_switchPage;
	//工具箱修复成功弹窗
	CHorizontalLayoutUI *m_toolSuccessWnd;
	CLabelUI* m_toolSuccessTileLabel;
	CLabelUI* m_toolSuccessContentLabel;
	CButtonUI* m_toolSuccessCloseBtn;
	CButtonUI* m_toolSuccessOkBtn;
	//工具箱修复失败弹窗
	CHorizontalLayoutUI *m_toolFailedWnd;
	CLabelUI* m_toolFailedTileLabel;
	CLabelUI* m_toolFailedContentLabel;
	CButtonUI* m_toolFailedCloseBtn;
	CButtonUI* m_toolFailedOkBtn;
	//工具箱修复正在修复弹窗
	CHorizontalLayoutUI *m_toolPopupWnd;
	CLabelUI* m_toolPopupTileLabel;
	CLabelUI* m_toolPopupContentLabel;
	CButtonUI* m_toolPopupCloseBtn;
	//重置网络控件
	CHorizontalLayoutUI *m_resetNetworkUI;
	CButtonUI* m_resetNetworkBtn;
	CButtonUI* m_closeResetNetWnd;
	CButtonUI* m_shutdownResetNetWnd;
	//检测系统服务控件
	CHorizontalLayoutUI *m_endServiceCheckUI_w;
	CButtonUI* m_checkServiceBtn;
	CButtonUI* m_closeServiceCheck_0;
	CButtonUI* m_closeServiceCheck_1;
	CTextUI* m_serviceFailedInfo;
	CTextUI* m_serviceSuccessInfo;

	//虚拟网卡安装控件
	CHorizontalLayoutUI* m_installAdapterFailedUI;
	CButtonUI* m_reinstallAdapterBtn;
	CButtonUI* m_adapterFailedCloseBtn;
	CButtonUI* m_adpterFailedCancelBtn;
	CButtonUI* m_installVirtualAdapterBtn;
	CButtonUI* m_removeVirtualAdapterBtn;

	//会员中心界面
	CHorizontalLayoutUI* m_memberCenterUI;
	CHorizontalLayoutUI* m_accexpirUI;
	CButtonUI* m_accExpirClose;
	CButtonUI* m_accExpirBtn;

	CButtonUI* m_stopAccBtn;
	CButtonUI* m_cancelAccBtn;
	CButtonUI* m_openGameCenterBtn;//打开游戏中心
	CButtonUI* m_openOnlineServiceBtn;//打开在线客服
	CButtonUI* m_openMemberCenterBtn;//打开会员中心
	CTextUI* m_memText;
	CLabelUI* m_memberNameLabel;
	CLabelUI* m_vipExpiryLabel;

	//加速设置页面
	CButtonUI* m_refreshDelayBtn;//延迟刷新
	
	CListUIEx* m_nodeListUI;
	CRingUI* m_nodeAnimation;
	CTextUI* m_accWarningText;
	CHorizontalLayoutUI* m_accWarningWnd;
	
	CButtonUI* m_getNodesFailed;

	COptionUI* m_speedMode[5];//加速模式,模式0为自动模式，1~4为模式1、2、3、4
	CHorizontalLayoutUI* m_refreshAnimationUI;//节点刷新动画
	CHorizontalLayoutUI* m_speedWayUI;
	CHorizontalLayoutUI* m_speedModeUI;
	
	//选择区服
	COptionUI* m_autoServerOp; //自动选择
	COptionUI* m_southEastAsiaServer; //东南亚
	COptionUI* m_easAsiaServer; // 东亚（日、韩）
	COptionUI* m_northAmericaServer; // 美洲
	COptionUI* m_europeanServer; //欧洲
	COptionUI* m_alternativeNode; //备选节点（区服直连节点）

private:
	AbstractCommunication * m_communication;
	TCHAR m_gameType;
	bool m_isSelectedAlternativeNode;// 备选节点是否开启
	int m_selectedSpeedMode;
	int m_selectedSeverZone; // 选择的服务器地区，0：自动，1：东南亚，2：韩服，3：美服，4：欧服
	LPCTSTR m_selectPageName;// 切换的右侧滑窗的TabLayout name
	
	std::vector<std::vector<CLabelUI*> > m_nodeServerLabVec;
	std::vector<_NodeServerInfo> m_nodeSeverList;

	int m_accset_tab;
	wstring m_selectedNode;   // 手动选择的节点
	wstring m_user;
	
	bool m_isUserVipExpired; // 判断用户会员是否过期

	enum SelectedServer
	{
		AUTO_SERVER = 0,
		SOUTH_EAST_ASIA, // sea
		EAST_ASIA, //ea
		NORTH_AMERICA, //na
		EUROPEAN //eur
	};

public:
	DUI_DECLARE_MESSAGE_MAP()
	virtual void Onclose(TNotifyUI& msg);
	virtual void OnResetNetWork(TNotifyUI& msg);
	virtual void OnRebootPC(TNotifyUI& msg);
	virtual void OnOnlineService(TNotifyUI& msg);
	virtual void OnVIPCenter(TNotifyUI& msg);
	virtual void OnOpenMember(TNotifyUI& msg);
	void OnToolclose(TNotifyUI& msg);
	void OnAccSetConfirmBtn(TNotifyUI& msg);
	void OnAccWarningCloseBtn(TNotifyUI& msg);
	void OnAccWarningOKBtn(TNotifyUI& msg);
};

