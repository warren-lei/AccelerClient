#include "stdafx.h"
#include "CPayWnd.h"
#include "base/sys_string_conversions.h"
#include "ProfileWapper.h"

CPayWnd::CPayWnd(bool isShowExpir)
	: m_goodsType("monthly")
	, m_payMoneyInt(0)
	, m_queryOrderStatusTime(0)
	, m_isShowExpirLabel(isShowExpir)
	, m_payWayOption(WECHAT_PAY)
{
	m_goodsInfoVec = GetInterfaceLibraryInfo()->getGoodsPriceInfo();
}

CPayWnd::~CPayWnd()
{
}

void CPayWnd::InitWindow()
{
	m_closeBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("close_btn")));
	m_payBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("pay_btn")));

	m_monthPrice = static_cast<COptionUI*>(m_pm.FindControl(_T("month_price")));
	m_seasonPrice = static_cast<COptionUI*>(m_pm.FindControl(_T("season_price")));
	m_yearPrice = static_cast<COptionUI*>(m_pm.FindControl(_T("year_price")));
	m_wechatPayOption = static_cast<COptionUI*>(m_pm.FindControl(_T("wechat_pay_btn")));
	m_alipayOption = static_cast<COptionUI*>(m_pm.FindControl(_T("alipay_btn")));

	m_originMonthPrice = static_cast<CLabelUI*>(m_pm.FindControl(_T("origin_month")));
	m_originSeasonPrice = static_cast<CLabelUI*>(m_pm.FindControl(_T("origin_season")));
	m_originYearPrice = static_cast<CLabelUI*>(m_pm.FindControl(_T("origin_year")));

	m_actIconMonth = static_cast<CLabelUI*>(m_pm.FindControl(_T("act_month")));
	m_actIconSeason = static_cast<CLabelUI*>(m_pm.FindControl(_T("act_season")));
	m_actIconYear = static_cast<CLabelUI*>(m_pm.FindControl(_T("act_year")));

	m_desDetail = static_cast<CLabelUI*>(m_pm.FindControl(_T("des_detail")));
	m_payMoney = static_cast<CLabelUI*>(m_pm.FindControl(_T("pay_money")));
	m_realDays = static_cast<CLabelUI*>(m_pm.FindControl(_T("plus_days")));

	m_payTabLayout = static_cast<CTabLayoutUI*>(m_pm.FindControl(_T("pay_tab")));

	//二维码界面
	m_qrcode = static_cast<CLabelUI*>(m_pm.FindControl(_T("qrcode")));
	m_oderNumber = static_cast<CLabelUI*>(m_pm.FindControl(_T("qr_oder_number")));
	m_userAccount = static_cast<CLabelUI*>(m_pm.FindControl(_T("qr_user_account")));
	m_qrGoodsType = static_cast<CLabelUI*>(m_pm.FindControl(_T("qr_goods_type")));
	m_qrPayMoney = static_cast<CLabelUI*>(m_pm.FindControl(_T("qr_pay_money")));
	m_payWayLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("pay_way_label")));

	// 充值成功界面
	m_payCompelteBtn = static_cast<CButtonUI*>(m_pm.FindControl(_T("pay_compelete_btn")));
	m_expirLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("expir_lab")));

	// 默认选择包月，边框高亮
	m_monthPrice->SetBorderColor(0xFF0198F9);

	wstring isShowExLab = ReadProFile(L"member_tips", L"almost_expired", L"", 100, util::GetUserConfigPath().c_str(), false);

	if (isShowExLab == L"1")
	{
		m_isShowExpirLabel = true;
	}
	else
	{
		m_isShowExpirLabel = false;
	}

	if (m_isShowExpirLabel)
	{
		m_expirLabel->SetVisible(true);
	}
	else
	{
		m_expirLabel->SetVisible(false);
	}

	initGoodsPrice();

	SetWindowPos(this->GetHWND(), HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}

void CPayWnd::Notify(TNotifyUI& msg)
{
	if (msg.sType == _T("windowinit"))
	{
	}
	else if (msg.sType == _T("click"))
	{
		if (msg.pSender == m_closeBtn || msg.pSender == m_payCompelteBtn)
		{
			ShowWindow(SW_HIDE);
			KillTimer(m_hWnd, QUERY_ORDERNUM_STATUS);
			m_queryOrderStatusTime = 0;

			std::wstring qrImagePath = util::GetCurrentProcessRootDir() + L"\\qr.bmp";
			if (DeleteFile(qrImagePath.c_str()) != 0)
			{
				printf("delete file success.\n");
				//VLOG(0) << "delete qr.bmp success";
			}
			else
			{
				printf("delete file failed.\n");
				//VLOG(0) << "delete qr.bmp failed";
			}
		}
		else if (msg.pSender == m_monthPrice)
		{
			m_goodsType = "monthly";
			m_monthPrice->SetBorderColor(0xFF0198F9);
			m_seasonPrice->SetBorderColor(0xFFE5E5E5);
			m_yearPrice->SetBorderColor(0xFFE5E5E5);

			m_desDetail->SetText(base::SysNativeMBToWide(m_goodsInfoVec["monthly"].describe).c_str());

			char tmpShowMonthPriceStr[1024] = "";
			sprintf(tmpShowMonthPriceStr, "￥%.1f", m_goodsInfoVec["monthly"].payment / 100.0);
			m_payMoney->SetText(base::SysNativeMBToWide(tmpShowMonthPriceStr).c_str());
			m_payMoneyInt = m_goodsInfoVec["monthly"].payment / 100.0;

			if (m_goodsInfoVec["monthly"].handsel > 0)
			{
				std::wstring days = L"（实际获得1个月+" + std::to_wstring(m_goodsInfoVec["monthly"].handsel) + L"天）";
				m_realDays->SetText(days.c_str());
			}
			else
			{
				m_realDays->SetText(L"");
			}
		}
		else if (msg.pSender == m_seasonPrice)
		{
			m_goodsType = "season";
			m_monthPrice->SetBorderColor(0xFFE5E5E5);
			m_seasonPrice->SetBorderColor(0xFF0198F9);
			m_yearPrice->SetBorderColor(0xFFE5E5E5);

			m_desDetail->SetText(base::SysNativeMBToWide(m_goodsInfoVec["season"].describe).c_str());

			char tmpShowSeasonPriceStr[1024] = "";
			sprintf(tmpShowSeasonPriceStr, "￥%.1f", m_goodsInfoVec["season"].payment / 100.0);
			m_payMoney->SetText(base::SysNativeMBToWide(tmpShowSeasonPriceStr).c_str());
			m_payMoneyInt = m_goodsInfoVec["season"].payment / 100.0;

			if (m_goodsInfoVec["season"].handsel > 0)
			{
				std::wstring days = L"（实际获得3个月+" + std::to_wstring(m_goodsInfoVec["season"].handsel) + L"天）";
				m_realDays->SetText(days.c_str());
			}
			else
			{
				m_realDays->SetText(L"");
			}
		}
		else if (msg.pSender == m_yearPrice)
		{
			m_goodsType = "yearly";
			m_monthPrice->SetBorderColor(0xFFE5E5E5);
			m_seasonPrice->SetBorderColor(0xFFE5E5E5);
			m_yearPrice->SetBorderColor(0xFF0198F9);

			m_desDetail->SetText(base::SysNativeMBToWide(m_goodsInfoVec["yearly"].describe).c_str());

			char tmpShowYearPriceStr[1024] = "";
			sprintf(tmpShowYearPriceStr, "￥%.1f", m_goodsInfoVec["yearly"].payment / 100.0);
			m_payMoney->SetText(base::SysNativeMBToWide(tmpShowYearPriceStr).c_str());
			m_payMoneyInt = m_goodsInfoVec["yearly"].payment / 100.0;

			if (m_goodsInfoVec["yearly"].handsel > 0)
			{
				std::wstring days = L"（实际获得12个月+" + std::to_wstring(m_goodsInfoVec["yearly"].handsel) + L"天）";
				m_realDays->SetText(days.c_str());
			}
			else
			{
				m_realDays->SetText(L"");
			}
		}
		else if (msg.pSender == m_payBtn)
		{
			payBtnClickEvent();
		}
		else if (msg.pSender == m_wechatPayOption)
		{
			m_wechatPayOption->SetBorderColor(0xFF0198F9);
			m_alipayOption->SetBorderColor(0xFFE5E5E5);
			m_payWayOption = WECHAT_PAY;
		}
		else if (msg.pSender == m_alipayOption)
		{
		    m_wechatPayOption->SetBorderColor(0xFFE5E5E5);
		    m_alipayOption->SetBorderColor(0xFF0198F9);
			m_payWayOption = ALIPAY;
		}
	}
}

LRESULT CPayWnd::OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	bHandled = FALSE;
	PostQuitMessage(0L);
	return 0;
}

LRESULT CPayWnd::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;
	BOOL hHandled = TRUE;

	switch (uMsg)
	{
		case WM_DESTROY:
			lRes = OnDestroy(uMsg, wParam, lParam, hHandled);
			break;
		case WM_TIMER:
			lRes = OnTimer(uMsg, wParam, lParam, bHandled);
			break;
		default:
			break;
	}

	if (bHandled) return lRes;
	if (m_pm.MessageHandler(uMsg, wParam, lParam, lRes)) return lRes;
	return CWindowWnd::HandleMessage(uMsg, wParam, lParam);
}

LRESULT CPayWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	LRESULT lRes = 0;
	switch (uMsg)
	{
		case WM_TIMER:
			lRes = OnTimer(uMsg, wParam, lParam, bHandled);
			break;
	}
	return WindowImplBase::HandleCustomMessage(uMsg, wParam, lParam, bHandled);
}

LRESULT CPayWnd::OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	if (QUERY_ORDERNUM_STATUS == wParam)
	{
		m_queryOrderStatusTime += 5;

		int orderStatus = GetInterfaceLibraryInfo()->requeryPayStatus(m_queryOderNum);

		if (orderStatus == 1)
		{
			WriteProFile(L"member_tips", L"almost_expired", L"0", util::GetUserConfigPath().c_str(), false);
			m_payTabLayout->SelectItem(m_pm.FindControl(L"pay_compelete_wnd"));
			KillTimer(m_hWnd, QUERY_ORDERNUM_STATUS);
			m_queryOrderStatusTime = 0;
			return 0;
		}

		// 订单查询超过5分钟，定时间隔加长到15秒
		if (m_queryOrderStatusTime > 300)
		{
			m_queryOrderStatusTime = 0;
			KillTimer(m_hWnd, QUERY_ORDERNUM_STATUS);
			::SendMessage(m_hWnd, WM_TIMER, QUERY_ORDERNUM_STATUS, lParam);
			SetTimer(m_hWnd, QUERY_ORDERNUM_STATUS, 15000, NULL);
		}
	}

	return 0;
}

LPCTSTR CPayWnd::GetWindowClassName() const
{
	return _T("PayWnd");
}

CDuiString CPayWnd::GetSkinFile()
{
	return _T("PayWnd.xml");
}


void CPayWnd::initGoodsPrice()
{
	char tmpMStr[1024] = "";
	sprintf(tmpMStr, "包月￥%.1f", m_goodsInfoVec["monthly"].payment / 100.0);
	m_monthPrice->SetText(base::SysNativeMBToWide(tmpMStr).c_str());

	char tmpSStr[1024] = "";
	sprintf(tmpSStr, "包季%.1f", m_goodsInfoVec["season"].payment / 100.0);
	m_seasonPrice->SetText(base::SysNativeMBToWide(tmpSStr).c_str());

	char tmpYStr[1024] = "";
	sprintf(tmpYStr, "包年￥%.1f", m_goodsInfoVec["yearly"].payment / 100.0);
	m_yearPrice->SetText(base::SysNativeMBToWide(tmpYStr).c_str());


	char tmpOMStr[1024] = "";
	sprintf(tmpOMStr, "原价%.1f", m_goodsInfoVec["monthly"].payable / 100.0);
	m_originMonthPrice->SetText(base::SysNativeMBToWide(tmpOMStr).c_str());

	char tmpOSStr[1024] = "";
	sprintf(tmpOSStr, "原价%.1f", m_goodsInfoVec["season"].payable / 100.0);
	m_originSeasonPrice->SetText(base::SysNativeMBToWide(tmpOSStr).c_str());

	char tmpOYStr[1024] = "";
	sprintf(tmpOYStr, "原价%.1f", m_goodsInfoVec["yearly"].payable / 100.0);
	m_originYearPrice->SetText(base::SysNativeMBToWide(tmpOYStr).c_str());

	if (m_goodsInfoVec["monthly"].favorable == 1)
	{
		m_actIconMonth->SetVisible();
	}
	else
	{
		m_actIconMonth->SetVisible(false);
	}

	if (m_goodsInfoVec["season"].favorable == 1)
	{
		m_actIconSeason->SetVisible();
	}
	else
	{
		m_actIconMonth->SetVisible(false);
	}


	if (m_goodsInfoVec["yearly"].favorable == 1)
	{
		m_actIconYear->SetVisible();
	}
	else
	{
		m_actIconMonth->SetVisible(false);
	}

	// 设置默认的活动描述
	m_desDetail->SetText(base::SysNativeMBToWide(m_goodsInfoVec["monthly"].describe).c_str());

	// 设置默认显示的商品价格
	char tmpShowYearPriceStr[1024] = "";
	sprintf(tmpShowYearPriceStr, "￥%.1f", m_goodsInfoVec["monthly"].payment / 100.0);
	m_payMoney->SetText(base::SysNativeMBToWide(tmpShowYearPriceStr).c_str());
	m_payMoneyInt = m_goodsInfoVec["monthly"].payment / 100.0;

	if (m_goodsInfoVec["monthly"].handsel > 0)
	{
		std::wstring days = L"（实际获得1个月+" + std::to_wstring(m_goodsInfoVec["monthly"].handsel) + L"天）";
		m_realDays->SetText(days.c_str());
	}
	else
	{
		m_realDays->SetText(L"");
	}
}

void CPayWnd::payBtnClickEvent()
{
	if (m_payWayOption == WECHAT_PAY)
	{
		m_payWayLabel->SetText(L"使用微信扫码支付");
	}
	else if (m_payWayOption == ALIPAY)
	{
		m_payWayLabel->SetText(L"使用支付宝扫码支付");
	}
	else
	{
		LOG(0) << "error pay way option.";
		return;
	}

	PayRequestInfo pInfo = GetInterfaceLibraryInfo()->getUserPayInfo(m_goodsType, m_payWayOption);
	QRGenerator(pInfo.qrUrl.c_str(), base::SysWideToNativeMB(util::GetCurrentProcessRootDir() + L"\\qr.bmp").c_str());

	m_queryOderNum = pInfo.orderNumber;
	::SendMessage(m_hWnd, WM_TIMER, QUERY_ORDERNUM_STATUS, 0);
	SetTimer(m_hWnd, QUERY_ORDERNUM_STATUS, 5000, NULL);

	showQrPageContent(pInfo, m_goodsType, m_payMoneyInt);
	m_payTabLayout->SelectItem(m_pm.FindControl(L"pay_content_wnd"));
}

void CPayWnd::showQrPageContent(PayRequestInfo pInfo, std::string goodsType, int payMoney)
{
	std::wstring qrImage = util::GetCurrentProcessRootDir() + L"\\qr.bmp";
	m_qrcode->SetBkImage(qrImage.c_str());
	m_oderNumber->SetText(base::SysNativeMBToWide(pInfo.orderNumber).c_str());
	m_userAccount->SetText(base::SysNativeMBToWide(pInfo.userName).c_str());

	if (goodsType == "monthly")
	{
		std::wstring gType = L"包月￥ " + std::to_wstring(payMoney);
		m_qrGoodsType->SetText(gType.c_str());
	}
	else if (goodsType == "season")
	{
		std::wstring gType = L"包季￥ " + std::to_wstring(payMoney);
		m_qrGoodsType->SetText(gType.c_str());
	}
	else if (goodsType == "yearly")
	{
		std::wstring gType = L"包年￥ " + std::to_wstring(payMoney);
		m_qrGoodsType->SetText(gType.c_str());
	}

	std::wstring pMoney = L"￥" + std::to_wstring(payMoney);
	m_qrPayMoney->SetText(pMoney.c_str());
}
