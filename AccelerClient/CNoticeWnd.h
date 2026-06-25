#pragma once

#include "stdafx.h"

struct WideCharClientNoticeInfo
{
	std::wstring content;
	std::wstring title;
	std::wstring url;
	int noticeID;
	int retCode;
	long long timestamp;
	long long deadline;

	WideCharClientNoticeInfo() 
		: noticeID(0)
		, timestamp(0)
		, retCode(0)
	    , deadline(0)
	{
	}
};

class CNoticeWnd : public WindowImplBase
{
public:
	CNoticeWnd(AbstractCommunication* comm);
	~CNoticeWnd();

	void Notify(TNotifyUI& msg);
	void InitWindow();

	LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	LPCTSTR GetWindowClassName() const;
	CDuiString GetSkinFile();

	void noticeWindowAnimation();
	void showNoticeWindow();
	void requestNoticeInfo();

private:
	CButtonUI* m_closeWndBtn;
	CButtonUI* m_clickDetailBtn;
	COptionUI* m_noMoreDisplayOp;
	CLabelUI* m_noticeTileLabel;
	CLabelUI* m_noticeContentLabel;

private:
	int m_screenWidth;
	int m_screenHeight;
	int m_windowMoveSpeed;
	std::vector<WideCharClientNoticeInfo> m_noticeVec; // 公告容器，目前只有一个公告
	base::Timer* m_moveTimer;
	AbstractCommunication * m_communication;
};
