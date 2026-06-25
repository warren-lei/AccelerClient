#pragma once
#include "stdafx.h"

#define QUERY_ORDERNUM_STATUS 1100

class CPayWnd : public WindowImplBase
{
public:
	CPayWnd(bool isShowExpir = false);
	~CPayWnd();

	void Notify(TNotifyUI& msg);
	void InitWindow();

	LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled);

	LPCTSTR GetWindowClassName() const;
	CDuiString GetSkinFile();

	void initGoodsPrice();
	void payBtnClickEvent();

	void showQrPageContent(PayRequestInfo pInfo, std::string goodsType, int payMoney);

private:
	CButtonUI* m_closeBtn;
	CButtonUI* m_payBtn;

	COptionUI* m_monthPrice;
	COptionUI* m_seasonPrice;
	COptionUI* m_yearPrice;
	COptionUI* m_wechatPayOption;
	COptionUI* m_alipayOption;

	CLabelUI* m_originMonthPrice;
	CLabelUI* m_originSeasonPrice;
	CLabelUI* m_originYearPrice;

	CLabelUI* m_actIconMonth;
	CLabelUI* m_actIconSeason;
	CLabelUI* m_actIconYear;

	CLabelUI* m_desDetail;

	CLabelUI* m_payMoney;
	CLabelUI* m_realDays;

	CTabLayoutUI* m_payTabLayout;

	CLabelUI* m_qrcode;
	CLabelUI* m_oderNumber;
	CLabelUI* m_userAccount;
	CLabelUI* m_qrGoodsType;
	CLabelUI* m_qrPayMoney;
	CLabelUI* m_expirLabel;

	CLabelUI* m_payWayLabel;
	CButtonUI* m_payCompelteBtn;

private:
	std::map<std::string, PriceInfo> m_goodsInfoVec;
	std::string m_goodsType;
	std::string m_queryOderNum;
	int m_payWayOption;
	int m_payMoneyInt;
	int m_queryOrderStatusTime;
	bool m_isShowExpirLabel;

private:
	enum PayWayOption
	{
		WECHAT_PAY = 0,
		ALIPAY
	};
};
