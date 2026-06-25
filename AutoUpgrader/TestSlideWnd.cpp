#include "stdafx.h"
#include "TestSlideWnd.h"

#include "stdafx.h"
#include "MainWnd.h"
#include "SlideWnd.h"
#include "unzip.h"
#include <process.h>
#include <regex>
#include <io.h>
#include <atlstr.h>
#include  "SEA_Reg_Op.H"


CTestSlideWnd::CTestSlideWnd(void)
	: pEdit(NULL)
	, pTabLayout(NULL)
	, pProgress(NULL)
	, m_pBtnClose(NULL)
	, pLabel(NULL)
	, pOpt(NULL)
	, m_browse(NULL)
	, m_startApp(NULL)
	, m_protocol(NULL)
	, logoLabel(NULL)
	, pageNum(0)
{
	dotImage[0] = NULL;
	dotImage[1] = NULL;
	for (int i = 0; i < 5; ++i)
	{
		bkImage[i] = NULL;
		dotLabel[i] = NULL;
	}

	for (int i = 0; i < 1024; ++i)
	{
		slogan[i] = NULL;
		sloganTitle[i] = NULL;
	}

}

CTestSlideWnd::~CTestSlideWnd()
{
}

void CTestSlideWnd::InitWindow()
{
	//WindowImplBase::InitWindow();
	//pTabLayout = static_cast<CTabLayoutUI *>(m_pm.FindControl(_T("UpgraderProgress")));
	//pProgress = static_cast<CProgressUI *>(m_pm.FindControl(_T("progress_bar")));

	//m_startUsingBtn = static_cast<CButtonUI *>(m_pm.FindControl(_T("startBtn")));
	//m_checkUpdateLog = static_cast<CButtonUI *>(m_pm.FindControl(_T("CheckUpdateLog")));
	//m_leftArrowBtn = static_cast<CButtonUI *>(m_pm.FindControl(_T("leftArrow")));
	//m_rightArrowBtn = static_cast<CButtonUI *>(m_pm.FindControl(_T("rightArrow")));
	//m_sloganContent_0 = static_cast<CLabelUI*>(m_pm.FindControl(_T("content_0")));
	//m_sloganContent_1 = static_cast<CLabelUI*>(m_pm.FindControl(_T("content_1")));
	//advertisingPic = static_cast<CLabelUI*>(m_pm.FindControl(_T("advertising_pic")));

	//for (int i = 0; i < 5; ++i)
	//{
	//	CString dotLableName;
	//	dotLableName.Format(_T("switch_label_%d"), i);
	//	dotLabel[i] = static_cast<CLabelUI*>(m_pm.FindControl(dotLableName));
	//}

	//bkImage[0] = _T("img_1_2x.png");
	//bkImage[1] = _T("img_2_2x.png");
	//bkImage[2] = _T("img_3_2x.png");
	//bkImage[3] = _T("img_4_2x.png");
	//bkImage[4] = _T("img_5_2x.png");

	//sloganTitle[0] = _T("真正的品质升级");
	//sloganTitle[1] = _T("首屈一指的电竞骨干网");
	//sloganTitle[2] = _T("省级电竞节点服务器");
	//sloganTitle[3] = _T("一键全服加速");
	//sloganTitle[4] = _T("兼容各类宽带网络");

	//slogan[0] = _T("20省部署电竞骨干网，10省延迟小于5ms\n游戏服像搬到了家门口一样！");
	//slogan[1] = _T("采用最佳GPN游戏网络策略\n数据省内入网，全程98%路段享在线！");
	//slogan[2] = _T("全部署云计算系统，SLA云服务带来99.99%稳定保障！");
	//slogan[3] = _T("换游戏区服，无需切换加速节点\n有效减少误入不良服务器的情况");
	//slogan[4] = _T("完美支持三大运营商网络\n绝大多数小众宽带也能如鱼得水！");

	//dotImage[0] = _T("file='slider_setting.png' source='28,0,42,18'");
	//dotImage[1] = _T("file='slider_setting.png' source='0,0,14,18'");

	//m_leftArrowBtn->SetVisible(false);//第一页的左侧箭头是隐藏的
	//m_sloganContent_1->SetTextStyle(DT_WORDBREAK);//支持换行
	//m_sloganContent_1->SetTextStyle(DT_CENTER);//文字居中
	//m_sloganContent_1->SetText(slogan[0]);

	//showUpdateLogInfo();

}

LRESULT CTestSlideWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;
	switch (uMsg)
	{
	case WM_USER_UPDATE_PROGRESSOR: lRes = OnUpdateProcessor(uMsg, wParam, lParam, bHandled); break;
	default: break;
	}

	return lRes;
}

LRESULT CTestSlideWnd::OnUpdateProcessor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if (wParam > 99)
	{
		pProgress->SetValue(100);
		logoLabel->SetVisible(false);
		m_titleZone->SetVisible(false);
		pTabLayout->SelectItem(1);

	}
	else
	{
		pProgress->SetValue((int)wParam);
	}
	return 0;
}

void CTestSlideWnd::Notify(TNotifyUI &msg)
{
	if (msg.sType == _T("click"))
	{
		if (msg.pSender == m_startApp)
		{

		}
		else if (msg.pSender == m_startUsingBtn)
		{

		}
		else if (msg.pSender == m_leftArrowBtn)
		{
			--pageNum;
			switchPageLeftRight(false);
		}
		else if (msg.pSender == m_rightArrowBtn)
		{
			++pageNum;
			switchPageLeftRight(true);
		}
		else if (msg.pSender == m_checkUpdateLog)
		{
			showUpdateLogInfo();
		}

	}

	WindowImplBase::Notify(msg);
}

/*******************************************************************
函数名：switchPageLeftRight
功能：品牌宣传页面切换
参数：bool isRightBtn，true为点击向右切换页面按钮，false为点击向左切换页面按钮
********************************************************************/
void CTestSlideWnd::switchPageLeftRight(bool isRightBtn)
{
	if (pageNum >= 0 && pageNum < 5)
	{
		//第一页的左侧箭头是隐藏的
		if (pageNum == 0)
		{
			m_leftArrowBtn->SetVisible(false);
		}

		if (pageNum > 0)
		{
			m_leftArrowBtn->SetVisible(true);
		}

		if (pageNum < 4)
		{
			m_rightArrowBtn->SetVisible(true);
		}

		//最后一页的右侧箭头是隐藏的
		if (pageNum == 4)
		{
			m_rightArrowBtn->SetVisible(false);
		}

		if (isRightBtn)
		{
			//设置宣传标语
			setSlogan(pageNum);

			for (int i = 0; i < 5 && i != pageNum; ++i)
			{
				dotLabel[i]->SetBkImage(dotImage[1]);
			}

		}
		else
		{
			//设置宣传标语
			setSlogan(pageNum);

			for (int i = 4; i >= 0 && i != pageNum; --i)
			{
				dotLabel[i]->SetBkImage(dotImage[1]);
			}
		}
	}
}

/*******************************************************************
函数名：setSlogan
功能：设置宣传标语
参数：int pNum 页数
********************************************************************/
void CTestSlideWnd::setSlogan(int pNum)
{
	m_sloganContent_0->SetTextStyle(DT_WORDBREAK);
	m_sloganContent_0->SetTextStyle(DT_CENTER);
	m_sloganContent_0->SetText(sloganTitle[pNum]);
	m_sloganContent_1->SetTextStyle(DT_WORDBREAK);//支持换行
	m_sloganContent_1->SetTextStyle(DT_CENTER);//文字居中
	m_sloganContent_1->SetText(slogan[pNum]);
	advertisingPic->SetBkImage(bkImage[pNum]);

	dotLabel[pNum]->SetBkImage(dotImage[0]);
}

/*******************************************************************
函数名：showUpdateLog
功能：显示更新日志信息
参数：无
********************************************************************/
void CTestSlideWnd::showUpdateLogInfo()
{
	//CSliderWnd* pSettingSldierWnd = new CSliderWnd(_T("SlideWnd.xml"), this);
	//pSettingSldierWnd->Create(m_hWnd, _T(""), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);
	//pSettingSldierWnd->h3 = m_hWnd;
	//pSettingSldierWnd->CenterWindow();
	//pSettingSldierWnd->ShowWindow(SW_HIDE);

	//pSettingSldierWnd->switchToLogWnd(0);
}

void CTestSlideWnd::OnFinalMessage(HWND hWnd)
{
	WindowImplBase::OnFinalMessage(hWnd);
	PostQuitMessage(0);
	delete this;
}

void CTestSlideWnd::setup(void *str)
{

}

bool CTestSlideWnd::CreateLink(LPCTSTR lpSrc, LPCTSTR lpDest)
{
	return true;
}

bool CTestSlideWnd::UnzipFromResource(LPCTSTR lpRscName)
{
	return true;
}

bool CTestSlideWnd::SetHideAttribute(TCHAR * lpName)
{
	DWORD dwResult = ::GetFileAttributes(lpName);
	if (INVALID_FILE_ATTRIBUTES == dwResult)
	{
		return false;
	}
	if (!(FILE_ATTRIBUTE_HIDDEN & dwResult)) // 如果它不是隐藏的 
	{
		if (INVALID_FILE_ATTRIBUTES == ::SetFileAttributes(lpName, dwResult | FILE_ATTRIBUTE_HIDDEN))
		{
			return false;
		}
		return true;
	}
	else// 如果它已经是隐藏的，就当设置成功了 
	{
		return true;
	}
}

bool CTestSlideWnd::SetNorAttribute(TCHAR * lpName)
{
	DWORD dwResult = ::GetFileAttributes(lpName);
	if (INVALID_FILE_ATTRIBUTES == dwResult)
	{
		return false;
	}
	if ((FILE_ATTRIBUTE_HIDDEN & dwResult)) // 如果它是隐藏的 
	{
		dwResult &= ~FILE_ATTRIBUTE_HIDDEN;
		SetFileAttributes(lpName, dwResult);
		return true;
	}
	else// 如果它已经是隐藏的，就当设置成功了 
	{
		return true;
	}
}
