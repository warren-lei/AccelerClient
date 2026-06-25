#include "stdafx.h"
#include "CNoticeWnd.h"
#include "base\timer.h"

CNoticeWnd::CNoticeWnd(AbstractCommunication * comm) : m_communication(comm)
{
	m_moveTimer = new base::Timer(false, true);
	HDC hdc = GetDC(NULL);
	HWND hWnd;
	hWnd = ::FindWindow(_T("Shell_TrayWnd"), NULL);
	RECT rect;
	GetWindowRect(hWnd, &rect);

	m_screenWidth = GetDeviceCaps(hdc, HORZRES);
	m_screenHeight = GetDeviceCaps(hdc, VERTRES);

	int taskbar = rect.bottom - rect.top;
	if (taskbar < 0 || taskbar > 60)  taskbar = 40;
	m_screenHeight = m_screenHeight - taskbar;
}

CNoticeWnd::~CNoticeWnd()
{
}

void CNoticeWnd::InitWindow()
{
	m_closeWndBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("close_btn")));
	m_noticeTileLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("title")));
	m_noticeContentLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("content")));
	m_clickDetailBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("click_detail_btn")));
	m_noMoreDisplayOp = static_cast<COptionUI*>(m_pm.FindControl(_T("no_more_remind")));
}

void CNoticeWnd::Notify(TNotifyUI & msg)
{
	if (msg.sType == _T("click"))
	{
		if (msg.pSender == m_closeWndBtn)
		{
			ShowWindow(SW_HIDE);
		}
		else if (msg.pSender == m_clickDetailBtn)
		{

		}
		else if (msg.pSender == m_noMoreDisplayOp)
		{

		}
	}
}

LRESULT CNoticeWnd::OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	bHandled = FALSE;
	PostQuitMessage(0L);
	return 0;
}

LRESULT CNoticeWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	switch (uMsg)
	{
		case WM_SHOW_NOTICE_MSG:
		{
			showNoticeWindow();
			break;
		}
		default:
			break;
	}
	return 0;
}

LPCTSTR CNoticeWnd::GetWindowClassName() const
{
	return _T("Notice Window");
}

CDuiString CNoticeWnd::GetSkinFile()
{
	return _T("NoticeWnd.xml");
}

void CNoticeWnd::noticeWindowAnimation()
{
	RECT rec;
	GetWindowRect(this->GetHWND(), &rec);
	int rectWidth = rec.right - rec.left;
	int rectHeight = rec.bottom - rec.top;

	if (rec.top <= m_screenHeight - rectHeight)
	{
		::SetWindowPos(this->GetHWND(), HWND_NOTOPMOST, m_screenWidth - rectWidth, m_screenHeight, 0, 0, SWP_NOSIZE);
		MoveWindow(this->GetHWND(), m_screenWidth - rectWidth, m_screenHeight - rectHeight, rectWidth, rectHeight, SWP_NOSIZE);
		m_moveTimer->Stop();
	}
	else
	{
		::SetWindowPos(this->GetHWND(), HWND_TOPMOST, m_screenWidth - rectWidth, m_screenHeight, 0, 0, SWP_NOSIZE);
		MoveWindow(this->GetHWND(), m_screenWidth - rectWidth, rec.top + m_windowMoveSpeed, rectWidth, rectHeight, SWP_NOSIZE);
	}
}

void CNoticeWnd::showNoticeWindow()
{
	for (size_t i = 0; i < m_noticeVec.size(); i++)
	{
		TCHAR tID[100] = L"";
		GetPrivateProfileString(L"notice_msg", L"notice_id", L"", tID, 100, util::GetUserConfigPath().c_str());

		// 配置文件公告的ID和接口获取的公告ID相同，表示公告已经展示过，无需再次展示；公告过期也不展示
		// 如果ID不同，则需要展示
		if ((_wtoi(tID) - m_noticeVec[i].noticeID == 0) || (m_noticeVec[i].deadline - m_noticeVec[i].timestamp) < 0)
		{
			//continue;
		}

		// 加速成功状态下，不显示公告
		if (!IsWindowVisible(this->GetHWND()) && m_communication->accState != m_communication->ACC_SUCCESS)
		{
			if (!m_moveTimer->IsRunning())
			{
				// 加载公告具体信息
				m_noticeTileLabel->SetText(m_noticeVec[i].title.c_str());
				m_noticeContentLabel->SetText(m_noticeVec[i].content.c_str());

				RECT rec;
				GetWindowRect(this->GetHWND(), &rec);
				int iwidth = rec.right - rec.left;
				int iheight = rec.bottom - rec.top;
				::SetWindowPos(this->GetHWND(), HWND_TOPMOST, m_screenWidth - iwidth, m_screenHeight, 0, 0, SWP_NOSIZE);
				MoveWindow(this->GetHWND(), m_screenWidth - iwidth, m_screenHeight, iwidth, iheight, SWP_NOSIZE);

				m_windowMoveSpeed = -10;

				m_moveTimer->Start(FROM_HERE, base::TimeDelta::FromMilliseconds(15), base::Bind(&CNoticeWnd::noticeWindowAnimation, base::Unretained(this)));

				ShowWindow(SW_NORMAL);

				// 将公告ID写入本地配置文件
				WritePrivateProfileString(L"notice_msg", L"notice_id", std::to_wstring(m_noticeVec[i].noticeID).c_str(), util::GetUserConfigPath().c_str());
			}
		}
	}
}

void CNoticeWnd::requestNoticeInfo()
{
	ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([this]()
	{
		WideCharClientNoticeInfo wideCharClientInfo;
		ClientNoticeInfo clientNoticeInfo = GetInterfaceLibraryInfo()->getClientNoticeInfo();
		wideCharClientInfo.content = base::SysNativeMBToWide(clientNoticeInfo.content);
		wideCharClientInfo.noticeID = clientNoticeInfo.noticeID;
		wideCharClientInfo.timestamp = clientNoticeInfo.timestamp;
		wideCharClientInfo.deadline = clientNoticeInfo.deadline;
		wideCharClientInfo.title = base::SysNativeMBToWide(clientNoticeInfo.title);

		m_noticeVec.clear();
		m_noticeVec.push_back(wideCharClientInfo);

		::SendMessage(m_hWnd, WM_SHOW_NOTICE_MSG, 0, 0);
	}));
}
