#pragma once
#include "stdafx.h"
#include "MainWnd.h"
#include <atltypes.h>

class CSliderWnd : public CWindowWnd, public INotifyUI
{
public:
	CSliderWnd(LPCTSTR pszXMLPath, CMainWnd *pMainWnd);
	~CSliderWnd();

	LPCTSTR GetWindowClassName() const;
	UINT GetClassStyle() const;
	void OnFinalMessage(HWND /*hWnd*/);

	void Init();
	void Notify(TNotifyUI& msg);

	LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	//LRESULT OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	//LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnNcActivate(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnNcCalcSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnNcPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnGetMinMaxInfo(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnSysCommand(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	
	HWND h3;
	CSliderWnd* setSlider;
	CButtonUI* checkUpdateLog;
	TCHAR m_versionPath[1024];
	CLabelUI* m_updateContent;//更新内容

private:
	CPaintManagerUI	m_pm;
	CMainWnd* m_pMainWnd;
	CDuiString m_strXMLPath;
	CTabLayoutUI* m_switchToSlideWnd;
	CButtonUI* m_pBtnClose;//关闭按钮

	

};