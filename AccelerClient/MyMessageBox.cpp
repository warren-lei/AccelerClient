#include "stdafx.h"
#include "MyMessageBox.h"

// static
UINT MyMessageBox::ShowMessageBox(HWND hwnd, LPCTSTR content) 
{
	MyMessageBox msgBox(content);
	return msgBox.DoModal(hwnd);
}

DUI_BEGIN_MESSAGE_MAP(MyMessageBox, WindowImplBase)
DUI_ON_CLICK_CTRNAME(L"close_button", OnCloseWind)
DUI_ON_CLICK_CTRNAME(L"confirm_button", OnClickConfirm)
DUI_END_MESSAGE_MAP();

MyMessageBox::MyMessageBox(LPCTSTR title) : m_title(title)
{
}

MyMessageBox::~MyMessageBox()
{
}

LPCTSTR MyMessageBox::GetWindowClassName() const 
{
	return L"Message Box";
}

CDuiString MyMessageBox::GetSkinFile() 
{
	return L"MessageBox.xml";
}

void MyMessageBox::InitWindow()
{
	__super::InitWindow();
	m_pm.FindControl(L"tips_rich_edit")->SetText(m_title.c_str());
	m_pm.FindControl(L"version_label")->SetText(g_wVersionName.c_str());
}

LRESULT MyMessageBox::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (uMsg == WM_KEYDOWN)
	{
		if (wParam == VK_RETURN)
		{
			Close(IDOK);
		}
		else if (wParam == VK_ESCAPE) 
		{
			Close(IDCANCEL);
		}
	}

	return __super::HandleMessage(uMsg, wParam, lParam);
}

UINT MyMessageBox::DoModal(HWND parent)
{
	Create(parent, L"MyMessageBox", UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);
	CenterWindow();
	return ShowModal();
}

void MyMessageBox::OnClickConfirm(TNotifyUI& notify) 
{
	Close(IDOK);
}

void MyMessageBox::OnCloseWind(TNotifyUI& notify)
{
	Close(IDCANCEL);
}

void MyMessageBox::SetTitle(LPCTSTR title)
{
	m_title = title;
	m_pm.FindControl(L"tips_rich_edit")->SetText(m_title.c_str());
}