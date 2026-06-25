#include "stdafx.h"
#include "WindowDrawer.h"
#include "UserMsg.h"

WindowDrawer::WindowDrawer() 
	: m_wnd(NULL)
	, m_msg(NULL)
	, m_status(true)
	, m_movewndspeed(1)
	, movetotle(0)
{
	m_parenthwnd = NULL;
	timermove = new base::Timer(false, true);
}

WindowDrawer::~WindowDrawer()
{
}

void WindowDrawer::InitWindow()
{
	m_wnd = (CHorizontalLayoutUI*)m_pm.FindControl(_T("acc_msg_wnd"));
	m_msg = (CLabelUI*)m_pm.FindControl(_T("acc_msg_show"));
}


void WindowDrawer::SetPara(bool status, wstring msg)
{
	m_status = status;
	if (status)
	{
		m_msg->SetBkImage(_T("file='TaskSkin\\acc_suc_warn.png'"));
	}
	else {
		m_msg->SetBkImage(_T("file='TaskSkin\\acc_err_warn.png'"));
	}
	m_msg->SetText(msg.c_str());
	MoveWindow(this->GetHWND(), 0, -40, 360, 40, SWP_NOSIZE);
}


void WindowDrawer::LocationChange(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if (m_parenthwnd != NULL && IsWindowVisible(m_hWnd) && !timermove->IsRunning())
	{
		RECT rec;
		GetWindowRect(this->GetHWND(), &rec);
		::SendMessage(m_parenthwnd, WM_POPMOVE, rec.left, rec.top);
	}
}

void WindowDrawer::MouseHover()
{
	if (IsWindowVisible(m_hWnd) && !m_status)
	{
		MotionMove(false);
	}
}

void WindowDrawer::MotionMove(bool isshow)
{
	if (timermove->IsRunning()) return;
	if (!isshow)
	{
		//if (!IsWindowVisible(m_hWnd)) return;
		movetotle = 0;
		timermove->Start(FROM_HERE, base::TimeDelta::FromMilliseconds(3), base::LambdaClosure([this]() {
			movetotle = movetotle + m_movewndspeed;
			if (movetotle >= 40)
			{
				ShowWindow(false);
				MoveWindow(this->GetHWND(), 0, -40, 360, 40, SWP_NOSIZE);
				timermove->Stop();
			}
			else
			{
				MoveWindow(this->GetHWND(), 0, -movetotle, 360, 40, true);
			}
		}));
	}
	else
	{
		ShowWindow(true);
		movetotle = 40;
		timermove->Start(FROM_HERE, base::TimeDelta::FromMilliseconds(3), base::LambdaClosure([this]() 
		{
			movetotle = movetotle - m_movewndspeed;
			if (movetotle <= 0)
			{
				timermove->Stop();
				MoveWindow(this->GetHWND(), 0, 0, 360, 40, SWP_NOSIZE);
			}
			else
			{
				MoveWindow(this->GetHWND(), 0, -movetotle, 360, 40, true);
			}
		}));
	}
}

LRESULT WindowDrawer::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	switch (uMsg)
	{
	case WM_WINDOWPOSCHANGED:
		//LocationChange(uMsg, wParam, lParam, bHandled);
		break;
	case WM_NCMOUSEMOVE:
		MouseHover();
	default:
		break;
	}
	return 0;
}

LPCTSTR WindowDrawer::GetWindowClassName() const
{
	return _T("Window Drawer");
}

CDuiString WindowDrawer::GetSkinFile()
{
	return _T("PopWnd.xml");
}