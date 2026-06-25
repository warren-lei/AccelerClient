#pragma once
#include "stdafx.h"
#include "base/timer.h"

class WindowDrawer :public WindowImplBase
{
public:
	WindowDrawer();
	~WindowDrawer();

	virtual LPCTSTR GetWindowClassName(void) const;
	virtual CDuiString GetSkinFile();

	void InitWindow();

	void SetParentHWND(HWND parnet) { m_parenthwnd = parnet; };
	void SetPara(bool status, wstring msg);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	void LocationChange(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	void MotionMove(bool isShow);

private:
	void MouseHover();

private:
	CHorizontalLayoutUI* m_wnd;
	CLabelUI* m_msg;
	HWND m_parenthwnd;
	bool m_status;
	base::Timer* timermove;
	int m_movewndspeed;
	int movetotle;
};

