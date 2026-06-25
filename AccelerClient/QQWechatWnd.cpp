#include "stdafx.h"
#include "QQWechatWnd.h"

QQWechatWnd::QQWechatWnd()
{
}

QQWechatWnd::~QQWechatWnd()
{
}

void QQWechatWnd::InitWindow()
{
	m_closeBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("close_btn")));
}

void QQWechatWnd::Notify(TNotifyUI& msg)
{
	if (msg.sType == _T("windowinit"))
	{
	}
	else if (msg.sType == _T("click"))
	{
		if (msg.pSender == m_closeBtn)
		{
			ShowWindow(SW_HIDE);
		}
	}
}

LRESULT QQWechatWnd::OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;
	PostQuitMessage(0L);
	return 0;
}

LRESULT QQWechatWnd::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	return CWindowWnd::HandleMessage(uMsg, wParam, lParam);
}

LRESULT QQWechatWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	return 0;
}

LPCTSTR QQWechatWnd::GetWindowClassName() const
{
	return _T("QQWechatWnd");
}

CDuiString QQWechatWnd::GetSkinFile()
{
	return _T("QrCodeWnd.xml");
}

void QQWechatWnd::OnFinalMessage(HWND hWnd)
{
	__super::OnFinalMessage(hWnd);
	delete this;
}