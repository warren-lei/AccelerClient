#pragma once

class CRingUI:public CLabelUI
{
	enum
	{
		RING_TIMERID = 101,
	};
	DECLARE_DUICONTROL(CRingUI)
public:
	CRingUI();
	~CRingUI();

	LPCTSTR GetClass() const { return _T("Ring"); }
	LPVOID GetInterface(LPCTSTR pstrName);

	void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
	void SetBkImage(LPCTSTR pStrImage);
	virtual void DoEvent(TEventUI& event);
	virtual void PaintBkImage(HDC hDC);
  virtual void SetInternVisible(bool bVisible = true) override;

private:
	void InitImage();
	void DeleteImage();
	Gdiplus::Image* GdiplusLoadImage(LPCTSTR pstrPath);
	Gdiplus::Image* GdiplusLoadImage(LPVOID pBuf, size_t dwSize);
private:
	float m_fCurAngle;
	Gdiplus::Image* m_pBkimage;;
	int m_angle;
    int m_speed;
};

