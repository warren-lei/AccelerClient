#pragma once
#include "stdafx.h"

class CTestSlideWnd : public WindowImplBase
{
public:
	CTestSlideWnd();
	~CTestSlideWnd();

	LPCTSTR GetWindowClassName() const { return _T("SlideWndMainFrame"); }
	CDuiString GetSkinFile() { return _T("SlideWnd.xml"); }

	void InitWindow();
	void Notify(TNotifyUI &msg);
	void OnFinalMessage(HWND hWnd);

	bool SetHideAttribute(TCHAR * lpName);
	bool SetNorAttribute(TCHAR * lpName);
	bool UnzipFromResource(LPCTSTR lpRscName);
	bool CreateLink(LPCTSTR lpSrc, LPCTSTR lpDest);

	static void setup(void *str);

	//进度条更新的消息处理函数
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnUpdateProcessor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	/*******************************************************************
	函数名：switchPageLeftRight
	功能：品牌宣传页面切换
	参数：bool isRightBtn，true为点击向右切换页面按钮，false为点击向左切换页面按钮
	********************************************************************/
	void switchPageLeftRight(bool isRightBtn);


	/*******************************************************************
	函数名：setSlogan
	功能：设置宣传标语
	参数：int pNum 页数
	********************************************************************/
	void setSlogan(int pNum);

	/*******************************************************************
	函数名：showUpdateLog
	功能：显示更新日志信息
	参数：无
	********************************************************************/
	void showUpdateLogInfo();

private:
	CDuiString m_strInstallPath;
	//CDuiString	m_strXMLPath;
	TCHAR m_strReg[512]; //正则表达式str

	CEditUI *pEdit;
	CTabLayoutUI *pTabLayout;
	CProgressUI *pProgress;
	CButtonUI *pBtnInstall;
	CButtonUI *m_pBtnClose;
	CLabelUI *pLabel;
	COptionUI *pOpt;
	CButtonUI *m_browse;
	CButtonUI *m_startApp;
	CButtonUI *m_protocol;
	CButtonUI* m_checkUpdateLog;//查看更新内容

	CLabelUI* logoLabel;

	CButtonUI* m_startUsingBtn;//立即使用按钮
	CButtonUI* m_leftArrowBtn;//向左翻页按钮
	CButtonUI* m_rightArrowBtn;//向右翻页按钮

	CLabelUI* m_sloganContent_0;
	CLabelUI* m_sloganContent_1;
	CLabelUI* advertisingPic;
	CLabelUI* dotLabel[5];

	int pageNum;
	TCHAR* bkImage[5];//内容宣传背景图片
	TCHAR* slogan[1024];
	TCHAR* sloganTitle[1024];
	TCHAR* dotImage[2];

	CHorizontalLayoutUI* m_titleZone;

};