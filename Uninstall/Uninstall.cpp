// Uninstall.cpp : 定义应用程序的入口点。
//

#include "stdafx.h"
#include "Uninstall.h"
#include "MainWnd.h"

typedef void(_stdcall *TRIPLEDES)(unsigned char *, unsigned char *, unsigned char *, BOOL);
HINSTANCE 		m_h3Des;				// 加解密动态库
TRIPLEDES		m_fTripleDesFunction;	// 加解密函数地址
UCHAR			m_szKey[20];			// 加解密密钥

TCHAR userdata[1024];
TCHAR sExePath[1024];

void Encryptiondata(TCHAR *str, TCHAR *data);
void Decryptdata(TCHAR *str, TCHAR *data);
void TripleDesFunction(const char *pSourData, int nSourDataLen, char *pDesData, BOOL bDesFlag);
VOID UtiUNPACK(UCHAR * pSrc, UCHAR * pDest, SHORT len);
VOID UtiPACK(const UCHAR * pSrc, UCHAR * pDest, SHORT len);
BOOL ParaseDataAndLength(const CHAR *pLenAndData, CHAR *pData, int &nLen);
int split_str(tstring strSrc, STRVECTOR& vecDest, TCHAR cSep);

void InitResource()
{
#ifdef _DEBUG
	CPaintManagerUI::SetResourceType(UILIB_FILE);
	//CPaintManagerUI::SetResourceType(UILIB_ZIPRESOURCE);
#else
	CPaintManagerUI::SetResourceType(UILIB_ZIPRESOURCE);
#endif

	CDuiString strResourcePath = CPaintManagerUI::GetInstancePath();

	switch (CPaintManagerUI::GetResourceType())
	{
	case UILIB_FILE:
	{
		strResourcePath += _T("skin\\");
		CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
		break;
	}
	case UILIB_RESOURCE:
	{
		strResourcePath += _T("skin\\");
		CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
		CResourceManager::GetInstance()->LoadResource(_T("IDR_RES"), _T("xml"));
		break;
	}
	case UILIB_ZIP:
	{
		strResourcePath += _T("skin\\");
		CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
		CPaintManagerUI::SetResourceZip(_T("skin.zip"), true);
		break;
	}
	case UILIB_ZIPRESOURCE:
	{
		/*	strResourcePath += _T("skin\\");
		CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
		*/
		HRSRC hResource = ::FindResource(CPaintManagerUI::GetResourceDll(), _T("IDR_ZIPRES"), _T("ZIPRES"));

		if (hResource != NULL)
		{
			DWORD dwSize = 0;
			HGLOBAL hGlobal = ::LoadResource(CPaintManagerUI::GetResourceDll(), hResource);
			if (hGlobal != NULL)
			{
				dwSize = ::SizeofResource(CPaintManagerUI::GetResourceDll(), hResource);
				if (dwSize > 0)
				{
					CPaintManagerUI::SetResourceZip((LPBYTE)::LockResource(hGlobal), dwSize);
				}
			}
			::FreeResource(hResource);
		}

		break;
	}
	}
}


void TripleDesFunction(const char *pSourData, int nSourDataLen, char *pDesData, BOOL bDesFlag)
{
	UCHAR	szTempData[10] = { 0 };
	int		nPos = 0;

	//// 将数据分成8个长度一组，一组一组加解密
	for (; nPos < nSourDataLen; nPos += 8)
	{
		ZeroMemory(szTempData, sizeof(szTempData));
		memcpy(szTempData, pSourData + nPos, 8);

		/// 加解密
		m_fTripleDesFunction(m_szKey, szTempData, (PUCHAR)pDesData + nPos, bDesFlag);
	}

}


/**********************************************************************
名称：	UtiUNPACK
说明：	将十六进制数据数组转换成字符串
***********************************************************************/
VOID  UtiUNPACK(UCHAR * pSrc, UCHAR * pDest, SHORT len)
{
	SHORT i;
	UCHAR  ch1, ch2;
	for (i = 0; i < len; i++)
	{
		ch1 = (pSrc[i] & 0xF0) >> 4;
		ch2 = pSrc[i] & 0x0F;
		ch1 += (ch1 > 9) ? 0x37 : 0x30;
		ch2 += (ch2> 9) ? 0x37 : 0x30;
		pDest[i * 2] = ch1;
		pDest[i * 2 + 1] = ch2;
	}
}

/**********************************************************************
名称：	UtiPACK
说明：	字符串转换成十六进制数据数组
***********************************************************************/
VOID UtiPACK(const UCHAR * pSrc, UCHAR * pDest, SHORT len)
{
	SHORT i;
	UCHAR  ch1, ch2;
	for (i = 0; i < (len / 2); i++)
	{
		ch1 = toupper(pSrc[i * 2]);
		ch2 = toupper(pSrc[i * 2 + 1]);
		ch1 -= (ch1 > '9') ? 0x37 : 0x30;
		ch2 -= (ch2> '9') ? 0x37 : 0x30;
		pDest[i] = (ch1 << 4) | ch2;
	}
}


BOOL ParaseDataAndLength(const CHAR *pLenAndData, CHAR *pData, int &nLen)
{
	/// 先解析头两位数据，找出长度
	UCHAR szDataHead[5] = { 0 };

	szDataHead[0] = pLenAndData[0];
	szDataHead[1] = pLenAndData[1];

	USHORT	usDataLen = szDataHead[0];
	usDataLen = (usDataLen << 8) | szDataHead[1];
	nLen = usDataLen >> 4;

	/// 要还原成字符串的十六进制个数
	int		nTem = (nLen + 4) / 2;
	CHAR	szDataString[512] = { 0 };
	CHAR	szDataTemp[512] = { 0 };

	if (nTem > 256)
	{
		return FALSE;
	}

	UtiUNPACK((PUCHAR)pLenAndData, (PUCHAR)szDataString, nTem);
	strncpy(szDataTemp, szDataString + 3, nLen);
	UtiPACK((PUCHAR)szDataTemp, (PUCHAR)pData, nLen);
	nLen = nLen / 2;

	return TRUE;
}



void TCharToChar(const TCHAR *tchar, char* _char)
{
	int len;
	len = WideCharToMultiByte(CP_ACP, 0, tchar, -1, NULL, 0, NULL, NULL);
	WideCharToMultiByte(CP_ACP, 0, tchar, -1, _char, len, NULL, NULL);
}


void CharToTChar(const char* _char, TCHAR *tchar)
{
	int iLength;

	iLength = MultiByteToWideChar(CP_ACP, 0, _char, strlen(_char) + 1, NULL, 0);
	MultiByteToWideChar(CP_ACP, 0, _char, strlen(_char) + 1, tchar, iLength);
}


void Encryptiondata(TCHAR *str, TCHAR *data)
{
	char chStr[1024];
	TCharToChar(str, chStr);

	// 将明文字符串转换成十六进制数据
	memset(data, 0, sizeof(data));
	char  szDataDec[1024] = "";
	int nValueLen = strlen(chStr);
	ZeroMemory(szDataDec, sizeof(szDataDec));

	// 加密明文

	UtiUNPACK((PUCHAR)chStr, (PUCHAR)szDataDec, nValueLen);
	nValueLen = nValueLen * 2;	// 扩展后的字符串长度

	CHAR szDataLenBuff[5] = { 0 };
	sprintf(szDataLenBuff, "%03x", nValueLen);

	// 组合长度和数据
	CHAR szData[512] = { 0 };
	strncpy(szData, szDataLenBuff, 3);
	strncat(szData, szDataDec, nValueLen);

	// 加入补码
	int nCodeCount = 16 - ((nValueLen + 3) % 16);
	for (int i = 0; i < nCodeCount; i++)
	{
		strcat_s(szData, "F");
	}

	nValueLen = strlen(szData);
	ZeroMemory(szDataDec, sizeof(szDataDec));
	UtiPACK((PUCHAR)szData, (PUCHAR)szDataDec, nValueLen);
	nValueLen = nValueLen / 2;

	ZeroMemory(szData, sizeof(szData));
	TripleDesFunction(szDataDec, nValueLen, szData, TRUE);

	// 将16进制密文转换成字符串
	ZeroMemory(szDataDec, sizeof(szDataDec));
	UtiUNPACK((PUCHAR)szData, (PUCHAR)szDataDec, nValueLen);

	nValueLen = nValueLen * 2;
	ZeroMemory(szData, sizeof(szData));
	strncat(szData, szDataDec, nValueLen);

	CharToTChar(szData, data);

	return;
}

void Decryptdata(TCHAR *str, TCHAR *data)
{
	memset(data, 0, sizeof(data));
	char chStr[1024];
	sprintf(chStr, "%S", str);
	// 将明文字符串转换成十六进制数据
	char  szDataDec[1024] = "";
	int nValueLen = strlen(chStr);
	ZeroMemory(szDataDec, sizeof(szDataDec));
	UtiPACK((PUCHAR)chStr, (PUCHAR)szDataDec, nValueLen);
	nValueLen = nValueLen / 2;

	// 解密明文
	char szData[1024] = "";
	ZeroMemory(szData, sizeof(szData));
	TripleDesFunction(szDataDec, nValueLen, szData, FALSE);

	// 提取明文长度和明文数据本身
	char szDataTemp[1024] = "";
	ZeroMemory(szDataTemp, sizeof(szDataTemp));
	int len = 0;
	ParaseDataAndLength(szData, szDataTemp, len);
	ZeroMemory(szDataDec, sizeof(szDataDec));
	strncat(szDataDec, szDataTemp, len);

	wsprintf(data, _T("%S"), szDataDec);
	return;
}

int split_str(tstring strSrc, STRVECTOR& vecDest, TCHAR cSep)
{
	//当前分隔符位置和前一个分隔符位置
	STRPOS pos = 0;
	STRPOS prev_pos = 0;
	//轮流查找
	while ((pos = strSrc.find_first_of(cSep, pos)) != tstring::npos)
	{
		tstring strTemp = strSrc.substr(prev_pos, pos - prev_pos);
		vecDest.push_back(strTemp);
		prev_pos = ++pos;
	}
	//如果分隔符后没有数据也要拷入
	if (!strSrc.empty())
		vecDest.push_back(&strSrc[prev_pos]);
	//返回分割后子串个数
	return vecDest.size();
}

int APIENTRY _tWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPTSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	CPaintManagerUI::SetInstance(hInstance);
	InitResource();

	CMainWnd *pMain = new CMainWnd();
	pMain->Create(NULL, _T("Uninstall"), UI_WNDSTYLE_FRAME, WS_EX_WINDOWEDGE);
	pMain->CenterWindow();
	pMain->ShowModal();
	CResourceManager::GetInstance()->Release();
	return 0;
}