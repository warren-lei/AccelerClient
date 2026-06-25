#include "stdafx.h"
#include "CRingUI.h"
#include "unzip.h"
#include <Gdiplus.h>

using namespace Gdiplus;
IMPLEMENT_DUICONTROL(CRingUI)

CRingUI::CRingUI():m_fCurAngle(0.0f), m_pBkimage(NULL), m_angle(18), m_speed(50)
{

}


CRingUI::~CRingUI()
{
	if (m_pManager) m_pManager->KillTimer(this, RING_TIMERID);
 	DeleteImage();
}

LPVOID CRingUI::GetInterface(LPCTSTR pstrName)
{
	if (_tcscmp(pstrName, _T("Ring")) == 0) return static_cast<CRingUI*>(this);
	return CLabelUI::GetInterface(pstrName);
}

void CRingUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if (_tcscmp(pstrName, _T("bkimage")) == 0) SetBkImage(pstrValue);
	if (_tcscmp(pstrName, _T("angle")) == 0) m_angle = _wtoi(pstrValue);
    if (_tcscmp(pstrName, _T("speed")) == 0) m_speed = _wtoi(pstrValue);
	else CLabelUI::SetAttribute(pstrName, pstrValue);
}

void CRingUI::SetBkImage(LPCTSTR pStrImage)
{
	if (m_sBkImage == pStrImage) return;
	m_sBkImage = pStrImage;
	DeleteImage();
	Invalidate();
}

void CRingUI::DoEvent(TEventUI& event)
{
	 if (event.Type == UIEVENT_TIMER && event.wParam == RING_TIMERID) 
	 {
		 if (m_fCurAngle > 359)
		 {
			 m_fCurAngle = 0;
		 }
		 m_fCurAngle += m_angle;
		 Invalidate();
	 }
	 else
	 {
		 CLabelUI::DoEvent(event);
	 }
}

void CRingUI::PaintBkImage(HDC hDC)
{
	 if (m_pBkimage == NULL) 
	 {
		 InitImage();
	 }

	 if (m_pBkimage != NULL) 
	 {
		 RECT rcItem = m_rcItem;
		 int iWidth = rcItem.right - rcItem.left;
		 int iHeight = rcItem.bottom - rcItem.top;
		 Gdiplus::PointF centerPos(static_cast<Gdiplus::REAL>(rcItem.left + iWidth / 2), static_cast<Gdiplus::REAL>(rcItem.top + iHeight / 2));

		 Gdiplus::Graphics graphics(hDC);
		 graphics.TranslateTransform(centerPos.X, centerPos.Y);
		 graphics.RotateTransform(m_fCurAngle);
		 graphics.TranslateTransform(-centerPos.X, -centerPos.Y);//还原源点
		 graphics.DrawImage(m_pBkimage, rcItem.left, rcItem.top, iWidth, iHeight);
	 }
}

void CRingUI::SetInternVisible(bool bVisible)
{
  if (m_pBkimage && m_pManager) 
  {
    if (!bVisible) 
	{
      m_pManager->KillTimer(this, RING_TIMERID);
    }
    else 
	{
       m_pManager->SetTimer(this, RING_TIMERID, m_speed);
    }
  }

  CLabelUI::SetInternVisible(bVisible);
}

 void CRingUI::InitImage()
 {
	 m_pBkimage = GdiplusLoadImage(GetBkImage());
	 if (NULL == m_pBkimage) return;
	 if (m_pManager) m_pManager->SetTimer(this, RING_TIMERID, m_speed);
 }

 void CRingUI::DeleteImage()
 {
	 if (m_pBkimage != NULL)
	 {
		 delete m_pBkimage;
		 m_pBkimage = NULL;
	 }
 }


 int getzipflle(TCHAR *file,long& filesize)
 {
	 HRSRC hSrc = FindResource(NULL, _T("IDR_ZIPRES"), _T("ZIPRES"));
	 if (!hSrc)
	 {
		 return -1;
	 }
	 HGLOBAL hGlobal = LoadResource(NULL, hSrc);
	 if (!hGlobal)
		 return -1;
	 LPVOID lpRes = LockResource(hGlobal);
	 if (!lpRes)
	 {
		 FreeResource(hGlobal);
		 return -1;
	 }
	 DWORD dwSize = SizeofResource(NULL, hSrc);


	 HZIP hz = OpenZip(lpRes, dwSize, 0);
	 ZIPENTRY ze;
	 GetZipItem(hz, -1, &ze);
	 int num_items = ze.index;
	 TCHAR unzip_filename[MAX_PATH];
	 for (int i = 0; i < num_items; i++)
	 {
		 GetZipItem(hz, i, &ze);
		 wsprintf(unzip_filename, _T("%s"), ze.name);
		 if (lstrcmp(unzip_filename, file) == 0)
		 {
			 filesize = ze.unc_size;

			 CloseZip(hz);
			 FreeResource(hGlobal);
			 return i;
		 }
	 }

	 CloseZip(hz);
	 FreeResource(hGlobal);
	 return -1;
 }



 Gdiplus::Image* CRingUI::GdiplusLoadImage(LPCTSTR pstrPath)
 {
	 LPBYTE pData = NULL;
	 DWORD dwSize = 0;
	 do
	 {
		 CDuiString sFile = CPaintManagerUI::GetResourcePath();
		 CDuiString sFileZip = CPaintManagerUI::GetResourceZip();
		 if (sFileZip.IsEmpty()) {
			 sFile += pstrPath;
			 HANDLE hFile = ::CreateFile(sFile.GetData(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, \
				 FILE_ATTRIBUTE_NORMAL, NULL);
			 if (hFile == INVALID_HANDLE_VALUE) break;
			 dwSize = ::GetFileSize(hFile, NULL);
			 if (dwSize == 0) break;

			 DWORD dwRead = 0;
			 pData = new BYTE[dwSize];
			 ::ReadFile(hFile, pData, dwSize, &dwRead, NULL);
			 ::CloseHandle(hFile);

			 if (dwRead != dwSize) {
				 delete[] pData;
				 pData = NULL;
				 break;
			 }
		 }
		 else {
			 CDuiString key = pstrPath;
			 key.Replace(_T("\\"), _T("/"));
			 HRSRC hSrc = FindResource(NULL, _T("IDR_ZIPRES"), _T("ZIPRES"));
			 if (!hSrc)
			 {
				 break;
			 }
			 HGLOBAL hGlobal = LoadResource(NULL, hSrc);
			 if (!hGlobal)
				 break;
			 LPVOID lpRes = LockResource(hGlobal);
			 if (!lpRes)
			 {
				 FreeResource(hGlobal);
				 break;
			 }
			 dwSize = SizeofResource(NULL, hSrc);
			 HZIP hz = OpenZip(lpRes, dwSize, 0);
			 ZIPENTRY ze;
			 GetZipItem(hz, -1, &ze);
			 int num_items = ze.index;
			 TCHAR unzip_filename[MAX_PATH];
			 for (int i = 0; i < num_items; i++)
			 {
				 GetZipItem(hz, i, &ze);
				 wsprintf(unzip_filename, _T("%s"), ze.name);
				 if (lstrcmp(unzip_filename, key) == 0)
				 {
					 dwSize = ze.unc_size;
					 if (dwSize == 0) break;
					 pData = new BYTE[dwSize];
					 int res = UnzipItem(hz, i, pData, dwSize);
					 if (res != 0x00000000 && res != 0x00000600) {
						 delete[] pData;
						 pData = NULL;
						 if (!CPaintManagerUI::IsCachedResourceZip()) CloseZip(hz);
						 FreeResource(hGlobal);
						 break;
					 }
					 if (!CPaintManagerUI::IsCachedResourceZip()) CloseZip(hz);
					 CloseZip(hz);
					 FreeResource(hGlobal);
					 break;
				 }
			 }
		 }

	 } while (0);
	 while (!pData)
	 {
		 //读不到图片, 则直接去读取bitmap.m_lpstr指向的路径
		 HANDLE hFile = ::CreateFile(pstrPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		 if (hFile == INVALID_HANDLE_VALUE) break;
		 dwSize = ::GetFileSize(hFile, NULL);
		 if (dwSize == 0) break;

		 DWORD dwRead = 0;
		 pData = new BYTE[dwSize];
		 ::ReadFile(hFile, pData, dwSize, &dwRead, NULL);
		 ::CloseHandle(hFile);

		 if (dwRead != dwSize) {
			 delete[] pData;
			 pData = NULL;
		 }
		 break;
	 }

	 Gdiplus::Image* pImage = NULL;
	 if (pData != NULL) {
		 pImage = GdiplusLoadImage(pData, dwSize);
		 delete[] pData;
		 pData = NULL;
	 }
	 return pImage;
 }

 Gdiplus::Image* CRingUI::GdiplusLoadImage(LPVOID pBuf, size_t dwSize)
 {
	 HGLOBAL hMem = ::GlobalAlloc(GMEM_FIXED, dwSize);
	 BYTE* pMem = (BYTE*)::GlobalLock(hMem);
	 memcpy(pMem, pBuf, dwSize);
	 CComPtr<IStream> pStm = NULL;
	 ::CreateStreamOnHGlobal(hMem, TRUE, &pStm);
	 Gdiplus::Image *pImg = Gdiplus::Image::FromStream(pStm);
	 if (!pImg || pImg->GetLastStatus() != Gdiplus::Ok)
	 {
		 // pStm->Release();
		 ::GlobalUnlock(hMem);
		 return 0;
	 }
	 return pImg;
 }