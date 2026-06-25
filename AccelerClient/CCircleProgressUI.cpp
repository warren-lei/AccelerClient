#include "stdafx.h"
#include "CCircleProgressUI.h"
#include <gdiplus.h>
using namespace Gdiplus;
IMPLEMENT_DUICONTROL(CCircleProgressUI)

CCircleProgressUI::CCircleProgressUI():fgcolor1(0xFFFFFFFF), fgcolor2(0xFFFFFFFF)
{
}


CCircleProgressUI::~CCircleProgressUI()
{
}


LPVOID CCircleProgressUI::GetInterface(LPCTSTR pstrName)
{
	if (_tcsicmp(pstrName, _T("CircleProgress")) == 0)
		return static_cast<CCircleProgressUI*>(this);
	return CProgressUI::GetInterface(pstrName);
}

void CCircleProgressUI::SetPos(RECT rc, bool bNeedInvalidate /* = true */)
{
	CControlUI::SetPos(rc, bNeedInvalidate);
}

void CCircleProgressUI::SetBgColor(DWORD dwColor)
{
	m_dwBackColor = dwColor;
	Invalidate();
}
void CCircleProgressUI::SetFgColor(DWORD dwColor)
{
	m_dwForeColor = dwColor;
	Invalidate();
}
void CCircleProgressUI::SetCircleGradientColor2(DWORD dwColor)
{
	fgcolor2 = dwColor;
	Invalidate();
}
void CCircleProgressUI::SetCircleGradientColor1(DWORD dwColor)
{
	fgcolor1 = dwColor;
	Invalidate();
}

void CCircleProgressUI::PaintBkColor(HDC hDC)
{
	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	RECT rcPos = GetPos();
	Gdiplus::SolidBrush brush(Color(20, 0, 179, 116));
	g.FillPie(&brush, rcPos.left, rcPos.top, rcPos.right - rcPos.left, rcPos.bottom - rcPos.top, 0, 360);
	g.ReleaseHDC(hDC);
}

void CCircleProgressUI::PaintForeColor(HDC hDC)
{
	Gdiplus::Graphics g(hDC);
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	RECT rcPos = GetPos();
	Gdiplus::SolidBrush brush(Color(255,0,179,116));
	int nStartDegree = -90;
	float nSweepDegree = (360.0f*(m_nValue*1.0f / (m_nMax - m_nMin)));
	g.FillPie(&brush, rcPos.left, rcPos.top, rcPos.right - rcPos.left, rcPos.bottom - rcPos.top, static_cast<Gdiplus::REAL>(nStartDegree), nSweepDegree);

	Gdiplus::SolidBrush bkbrush(0xFF01ABFF);
	g.FillPie(&bkbrush, rcPos.left + 5, rcPos.top + 5, rcPos.right - rcPos.left - 10, rcPos.bottom - rcPos.top - 10, 0, 360);
	g.ReleaseHDC(hDC);

}
