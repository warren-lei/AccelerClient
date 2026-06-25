#include "stdafx.h"
#include "ParentHWND.h"


ParentHWND::ParentHWND()
{
}


ParentHWND::~ParentHWND()
{
}
void ParentHWND::InitWindow()
{
	SetIcon(IDI_ACCELERCLIENT);
}

LRESULT ParentHWND::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	switch (uMsg)
	{
	case WM_SYSCOMMAND:
		if (wParam == SC_RESTORE)
		{
			m_isMinWnd = false;
		}
		break;
	default:
		break;
	}
	return WindowImplBase::HandleCustomMessage(uMsg, wParam, lParam, bHandled);
}

bool ParentHWND::getIsMinWnd()
{
	return m_isMinWnd;
}

void ParentHWND::setIsMinWnd(bool para)
{
	m_isMinWnd = para;
}

CDuiString ParentHWND::GetSkinFile()
{
	return _T("ParentFree.xml");
}

LPCTSTR ParentHWND::GetWindowClassName(void) const
{
	return _T("ParentFree wnd");
}
