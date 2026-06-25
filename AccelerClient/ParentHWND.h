#pragma once
#include "stdafx.h"

class ParentHWND:public WindowImplBase
{
public:
	ParentHWND();
	~ParentHWND();

	void InitWindow();
	virtual CDuiString GetSkinFile();
	virtual LPCTSTR GetWindowClassName(void) const;
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	bool getIsMinWnd();
	void setIsMinWnd(bool para);

private:
	bool m_isMinWnd;
};

