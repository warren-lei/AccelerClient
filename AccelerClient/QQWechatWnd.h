#pragma once
#include "stdafx.h"

class QQWechatWnd : public WindowImplBase
{
public:
	QQWechatWnd();
	~QQWechatWnd();

	void Notify(TNotifyUI& msg);
	void InitWindow();

	LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	LPCTSTR GetWindowClassName() const;
	CDuiString GetSkinFile();
	virtual void OnFinalMessage(HWND hWnd);

private:
	CButtonUI* m_closeBtn;
};
