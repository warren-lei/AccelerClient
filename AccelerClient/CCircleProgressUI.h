#pragma once
class CCircleProgressUI:public CProgressUI
{
	DECLARE_DUICONTROL(CCircleProgressUI)
public:
	CCircleProgressUI();
	~CCircleProgressUI();

	LPCTSTR GetClass() const
	{
		return _T("CircleProgress");
	}

	LPVOID GetInterface(LPCTSTR pstrName);
	void SetPos(RECT rc, bool bNeedInvalidate /* = true */);

	void SetBgColor(DWORD dwColor);
	void SetFgColor(DWORD dwColor);

	void SetCircleGradientColor1(DWORD dwColor);
	void SetCircleGradientColor2(DWORD dwColor);
	
	void PaintBkColor(HDC hDC);
	void PaintForeColor(HDC hDC);

private:
	DWORD fgcolor1;
	DWORD fgcolor2;
};

