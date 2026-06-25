#include "stdafx.h"
#include "Encrypt.h"
#include "InterfaceLogic/StringTools.h"
#include "TripleDes/TripleDes.h"


namespace encrypt 
{
	UCHAR kEncryptKey[20] = { 0 };
	void Init() 
	{
		if (kEncryptKey[0] == 0) 
		{
			char szKeytmp[] = "vaieeComFenjiTech0424002019";
			ZeroMemory(kEncryptKey, sizeof(kEncryptKey));
			UtiPACK((PUCHAR)szKeytmp, kEncryptKey, static_cast<SHORT>(strlen(szKeytmp)));
		}
	}

	void TripleDesFunction(const char *pSourData
		, int nSourDataLen
		, char *pDesData
		, BOOL bDesFlag) 
	{
		UCHAR szTempData[10] = { 0 };
		int nPos = 0;

		// 将数据分成8个长度一组，一组一组加解密
		for (; nPos < nSourDataLen; nPos += 8)
		{
			ZeroMemory(szTempData, sizeof(szTempData));
			memcpy(szTempData, pSourData + nPos, 8);
			TripleDes(kEncryptKey, szTempData, (PUCHAR)pDesData + nPos, bDesFlag);
		}
	}

	BOOL ParaseDataAndLength(const CHAR *pLenAndData, CHAR *pData, int &nLen)
	{
		// 先解析头两位数据，找出长度
		UCHAR szDataHead[5] = { 0 };

		szDataHead[0] = pLenAndData[0];
		szDataHead[1] = pLenAndData[1];

		USHORT usDataLen = szDataHead[0];
		usDataLen = (usDataLen << 8) | szDataHead[1];
		nLen = usDataLen >> 4;

		// 要还原成字符串的十六进制个数
		int	nTem = (nLen + 4) / 2;
		CHAR szDataString[512] = { 0 };
		CHAR szDataTemp[512] = { 0 };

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

	void EncryptData(LPCTSTR str, TCHAR* data)
	{
		char chStr[1024];
		tcharToChar(str, chStr);

		// 将明文字符串转换成十六进制数据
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

		charToTchar(szData, data);

		return;
	}

	void DecryptData(LPCTSTR str, TCHAR* data)
	{
		memset(data, 0, sizeof(data));
		char chStr[1024];
		tcharToChar(str, chStr);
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

		charToTchar(szDataDec, data);
		return;
	}

	std::wstring EncryptData(LPCTSTR str)
	{
		TCHAR data[1024] = { 0 };
		EncryptData(str, data);
		return std::wstring(data);
	}

	std::wstring DecryptData(LPCTSTR str)
	{
		TCHAR data[1024] = { 0 };
		DecryptData(str, data);
		return std::wstring(data);
	}
}