#pragma once
#include "stdafx.h"

#ifdef _UNICODE
typedef std::wstring	tstring;
#else
typedef std::string		tstring;
#endif

typedef std::vector<tstring> STRVECTOR;
typedef tstring::size_type STRPOS;
//typedef ATL::CStringT< TCHAR, StrTraitMFC< TCHAR > > CString;

inline void charToTchar(const char *sourChar, TCHAR *destTchar)
{
	int iLength;
	iLength = MultiByteToWideChar(CP_ACP, 0, sourChar, strlen(sourChar), NULL, 0);//CP_ACP：当前系统ANSI代码页 
	MultiByteToWideChar(CP_ACP, 0, sourChar, strlen(sourChar) + 1, destTchar, iLength + 1);
}

inline void charTowchar(const char *sourChar, wchar_t *destWchar, int size)
{
	MultiByteToWideChar(CP_ACP, 0, sourChar,
		strlen(sourChar) + 1, destWchar, size / sizeof(destWchar[0]));
}

inline void tcharToChar(const TCHAR * sourTchar, char * destChar)
{
	int iLength;
	//获取字节长度   
	iLength = WideCharToMultiByte(CP_ACP, 0, sourTchar, -1, NULL, 0, NULL, NULL);
	//将tchar值赋给_char    
	WideCharToMultiByte(CP_ACP, 0, sourTchar, -1, destChar, iLength, NULL, NULL);
}

inline void byte2Hex(unsigned char bData, unsigned char hex[])
{
	int high = bData / 16, low = bData % 16;
	hex[0] = (high <10) ? ('0' + high) : ('A' + high - 10);
	hex[1] = (low <10) ? ('0' + low) : ('A' + low - 10);
}

/**********************************************************************
名称：	UtiUNPACK
说明：	将十六进制数据数组转换成字符串
***********************************************************************/
inline void UtiUNPACK(UCHAR * pSrc, UCHAR * pDest, SHORT len)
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
inline void UtiPACK(const UCHAR * pSrc, UCHAR * pDest, SHORT len)
{
	SHORT i;
	UCHAR  ch1, ch2;
	for (i = 0; i < (len / 2); i++)
	{
		ch1 = static_cast<UCHAR>(toupper(pSrc[i * 2]));
		ch2 = static_cast<UCHAR>(toupper(pSrc[i * 2 + 1]));
		ch1 -= (ch1 > '9') ? 0x37 : 0x30;
		ch2 -= (ch2> '9') ? 0x37 : 0x30;
		pDest[i] = (ch1 << 4) | ch2;
	}
}

inline int stringSplit(tstring strSrc, STRVECTOR& vecDest, TCHAR cSep)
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

static const std::string base64_chars =
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789+/";

inline bool isBase64(unsigned char c)
{
	return (isalnum(c) || (c == '+') || (c == '/'));
}

inline std::string base64Encode(unsigned char const* bytes_to_encode, unsigned int in_len)
{
	std::string ret;
	int i = 0;
	int j = 0;
	unsigned char char_array_3[3];
	unsigned char char_array_4[4];

	while (in_len--) 
	{
		char_array_3[i++] = *(bytes_to_encode++);
		if (i == 3) 
		{
			char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
			char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
			char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
			char_array_4[3] = char_array_3[2] & 0x3f;

			for (i = 0; (i <4); i++)
				ret += base64_chars[char_array_4[i]];
			i = 0;
		}
	}

	if (i)
	{
		for (j = i; j < 3; j++)
			char_array_3[j] = '\0';

		char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
		char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
		char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
		char_array_4[3] = char_array_3[2] & 0x3f;

		for (j = 0; (j < i + 1); j++)
			ret += base64_chars[char_array_4[j]];

		while ((i++ < 3))
			ret += '=';

	}

	return ret;

}

inline std::string base64Decode(std::string const& encoded_string)
{
	int in_len = encoded_string.size();
	int i = 0;
	int j = 0;
	int in_ = 0;
	unsigned char char_array_4[4], char_array_3[3];
	std::string ret;

	while (in_len-- && (encoded_string[in_] != '=') && isBase64(encoded_string[in_])) 
	{
		char_array_4[i++] = encoded_string[in_]; in_++;
		if (i == 4) 
		{
			for (i = 0; i <4; i++)
				char_array_4[i] = static_cast<unsigned char>(base64_chars.find(char_array_4[i]));

			char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
			char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
			char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

			for (i = 0; (i < 3); i++)
				ret += char_array_3[i];
			i = 0;
		}
	}

	if (i) 
	{
		for (j = i; j <4; j++)
			char_array_4[j] = 0;

		for (j = 0; j <4; j++)
			char_array_4[j] = static_cast<unsigned char>(base64_chars.find(char_array_4[j]));

		char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
		char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
		char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

		for (j = 0; (j < i - 1); j++) ret += char_array_3[j];
	}

	return ret;
}

inline std::wstring asciiToUnicode(const std::string& str)
{
	// 预算-缓冲区中宽字节的长度    
	int unicodeLen = MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, nullptr, 0);
	// 给指向缓冲区的指针变量分配内存    
	wchar_t *pUnicode = (wchar_t*)malloc(sizeof(wchar_t)*unicodeLen);
	// 开始向缓冲区转换字节    
	MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, pUnicode, unicodeLen);
	std::wstring ret_str = pUnicode;
	MessageBox(NULL, pUnicode, NULL, MB_OK);
	free(pUnicode);
	return ret_str;
}

inline int utf8ToUnicode(const char* strSource, CString& strUnicode)
{
	int wcsLen = ::MultiByteToWideChar(CP_UTF8, NULL, strSource, strlen(strSource), NULL, 0);
	wchar_t * wszString = new wchar_t[wcsLen + 1];
	::MultiByteToWideChar(CP_UTF8, NULL, strSource, strlen(strSource), wszString, wcsLen);
	wszString[wcsLen] = '\0';
	strUnicode.Format(_T("%s"), wszString);
	delete[] wszString;
	return 0;
}

inline std::wstring utf8ToUnicode(const char* src)
{
	if (src == NULL || src[0] == '\0')
	{
		return L"";
	}
	std::string strSrc(src);
	int length = MultiByteToWideChar(CP_UTF8, 0, strSrc.c_str(), -1, NULL, 0);
	wchar_t *buf = new wchar_t[length + 1];
	MultiByteToWideChar(CP_UTF8, 0, strSrc.c_str(), -1, buf, length);
	buf[length] = L'\0';
	std::wstring dest = buf;
	delete[] buf;
	return dest;
}

inline std::wstring Utf8ToUnicode1(const char* strSource)
{
	std::wstring dest = _T("");

	if (strSource == nullptr || strlen(strSource) <= 0)
		return dest;

	int wcsLen = ::MultiByteToWideChar(CP_UTF8, NULL, strSource, strlen(strSource), NULL, 0);
	wchar_t * wszString = new wchar_t[wcsLen + 1];
	::MultiByteToWideChar(CP_UTF8, NULL, strSource, strlen(strSource), wszString, wcsLen);
	wszString[wcsLen] = '\0';

	dest = wszString;
	delete[] wszString;
	return dest;
}

inline std::string utf8ToGBK(const std::string & strUTF8)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, strUTF8.c_str(), -1, NULL, 0);
	wchar_t* wstr = new wchar_t[len + 1];
	memset(wstr, 0, len + 1);
	MultiByteToWideChar(CP_UTF8, 0, strUTF8.c_str(), -1, wstr, len);
	len = WideCharToMultiByte(CP_ACP, 0, wstr, -1, NULL, 0, NULL, NULL);
	char* str = new char[len + 1];
	memset(str, 0, len + 1);
	WideCharToMultiByte(CP_ACP, 0, wstr, -1, str, len, NULL, NULL);
	std::string strTemp(str);
	if (wstr) delete[] wstr;
	if (str) delete[] str;
	return strTemp;
}

inline int unicodeToUtf8(TCHAR* szUnicode, char* dest, int dstLen)
{
	int ansiLen = ::WideCharToMultiByte(CP_UTF8, NULL, szUnicode, wcslen(szUnicode), NULL, 0, NULL, NULL);
	//同上，分配空间要给'\0'留个空间 
	if (ansiLen + 1 >dstLen)
	{
		//return -2;
		return -(ansiLen + 1);
	}
	//char* szAnsi = new char[ansiLen + 1]; 
	//转换 ++6
	//unicode版对应的strlen是wcslen 
	::WideCharToMultiByte(CP_UTF8, NULL, szUnicode, wcslen(szUnicode), dest, ansiLen, NULL, NULL);
	//最后加上'\0' 
	dest[ansiLen] = '\0';
	//Ansi版的MessageBox API 
	//printf("c:%s\n",szAnsi);
	return ansiLen;
	//写文本同ansi to unicode 
}

inline std::string stringToUTF8(const std::string& str)
{
	int nwLen = ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);

	wchar_t * pwBuf = new wchar_t[nwLen + 1];//一定要加1，不然会出现尾巴  
	ZeroMemory(pwBuf, nwLen * 2 + 2);

	::MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.length(), pwBuf, nwLen);

	int nLen = ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, -1, NULL, NULL, NULL, NULL);

	char * pBuf = new char[nLen + 1];
	ZeroMemory(pBuf, nLen + 1);

	::WideCharToMultiByte(CP_UTF8, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);

	std::string retStr(pBuf);

	delete[]pwBuf;
	delete[]pBuf;

	pwBuf = NULL;
	pBuf = NULL;

	return retStr;
}

inline int hexChar2value(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	else if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	else if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	assert(0);
	return 0;
}

int hexToDecimal(const char* szHex, int len)
{
	int result = 0;
	for (int i = 0; i < len; i++)
	{
		result += (int)pow((float)16, (int)len - i - 1) * hexChar2value(szHex[i]);
	}
	return result;
}

inline char* unicode2Utf8(const char* unicode)
{
	int len;
	len = WideCharToMultiByte(CP_UTF8, 0, (const wchar_t*)unicode, -1, NULL, 0, NULL, NULL);
	char *szUtf8 = (char*)malloc(len + 1);
	memset(szUtf8, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, (const wchar_t*)unicode, -1, szUtf8, len, NULL, NULL);
	return szUtf8;
}

inline char* ansi2Unicode(const char* str)
{
	int dwUnicodeLen = MultiByteToWideChar(CP_ACP, 0, str, -1, NULL, 0);
	if (!dwUnicodeLen)
	{
		return _strdup(str);
	}
	size_t num = dwUnicodeLen * sizeof(wchar_t);
	wchar_t *pwText = (wchar_t*)malloc(num);
	memset(pwText, 0, num);
	MultiByteToWideChar(CP_ACP, 0, str, -1, pwText, dwUnicodeLen);
	return (char*)pwText;
}

inline wchar_t* ansiToUnicode(char *str)
{
	DWORD dwNum = MultiByteToWideChar(CP_ACP, 0, str, -1, NULL, 0);
	wchar_t *pwText;
	pwText = new wchar_t[dwNum];
	if (!pwText)
	{
		delete[]pwText;
	}
	MultiByteToWideChar(CP_ACP, 0, str, -1, pwText, dwNum);
	return pwText;
}

inline char* convertAnsiToUtf8(const char* str)
{

	char* unicode = ansi2Unicode(str);
	char* utf8 = unicode2Utf8(unicode);
	free(unicode);
	return utf8;
}

inline int convUtf8ToUnicode(const char * strSource, CString & strUnicode)
{


	int wcsLen = ::MultiByteToWideChar(CP_UTF8, NULL, strSource, strlen(strSource), NULL, 0);
	wchar_t * wszString = new wchar_t[wcsLen + 1];
	::MultiByteToWideChar(CP_UTF8, NULL, strSource, strlen(strSource), wszString, wcsLen);
	wszString[wcsLen] = '\0';
	strUnicode.Format(_T("%s"), wszString);
	delete[] wszString;
	return 0;
}

//\brief Utf-8转Ansi
//\param strSource 源字符串
//\param strChAnsi 目标字符串s
//\return 0失败 1成功
inline int convertUtf8ToAnsi(CString& strSource, char * strChAnsi)
{
	if (strSource.GetLength() <= 0)
		return 0;
	CString strWChUnicode;
	strSource.TrimLeft();
	strSource.TrimRight();
	//strChAnsi.Empty();
	int iLenByWChNeed = MultiByteToWideChar(CP_UTF8, 0,
		(LPCCH)strSource.GetBuffer(0),
		strSource.GetLength(), //MultiByteToWideChar
		NULL, 0);
	int iLenByWchDone = MultiByteToWideChar(CP_UTF8, 0,
		(LPCCH)strSource.GetBuffer(0),
		strSource.GetLength(),
		(LPWSTR)strWChUnicode.GetBuffer(iLenByWChNeed * 2),
		iLenByWChNeed); //MultiByteToWideChar
	strWChUnicode.ReleaseBuffer(iLenByWchDone * 2);
	int iLenByChNeed = WideCharToMultiByte(CP_ACP, 0,
		(LPCWSTR)strWChUnicode.GetBuffer(0),
		iLenByWchDone,
		NULL, 0,
		NULL, NULL);
	int iLenByChDone = WideCharToMultiByte(CP_ACP, 0,
		(LPCWSTR)strWChUnicode.GetBuffer(0),
		iLenByWchDone,
		//strChAnsi.GetBuffer(iLenByChNeed),
		strChAnsi,
		iLenByChNeed,
		NULL, NULL);
	//	strChAnsi.ReleaseBuffer(iLenByChDone);
	if (iLenByWChNeed != iLenByWchDone || iLenByChNeed != iLenByChDone)
		return 1;

	return 0;
}

inline TCHAR* strRemov(TCHAR* dst, const TCHAR* src, TCHAR ch)
{
	int i = -1, j = 0;
	while (src[++i])
		if (src[i] != ch)
			dst[j++] = src[i];
	dst[j] = '\0';
	return dst;
}

inline bool strIsEmail(tstring & strEmail)
{
	const std::wregex  patternEmail(_T("\\w[-\\w.+]*@([A-Za-z0-9][-A-Za-z0-9]+\\.)+[A-Za-z]{2,14}"));
	return std::regex_match(strEmail, patternEmail);
	/*if (std::regex_match(strEmail,patternEmail) == false)
	{
	const std::wregex  pattern_Phone(_T("0?(13|14|15|18)[0-9]{9}"));
	return std::regex_match(strEmail,pattern_Phone);
	}
	return true;*/

}

inline std::string Utf8ToUnicode(std::string strSource)
{
	std::wstring dest = _T("");

	if (strSource.size() <= 0)
		return "";

	int wcsLen = ::MultiByteToWideChar(CP_UTF8, NULL, strSource.c_str(), strSource.size(), NULL, 0);
	wchar_t * wszString = new wchar_t[wcsLen + 1];
	::MultiByteToWideChar(CP_UTF8, NULL, strSource.c_str(), strSource.size(), wszString, wcsLen);
	wszString[wcsLen] = '\0';

	dest = wszString;
	delete[] wszString;

	// wstring转string
	unsigned len = dest.size() * 4;
	setlocale(LC_CTYPE, "");
	char *p = new char[len];
	wcstombs(p, dest.c_str(), len);
	std::string str1(p);
	delete[] p;
	return str1;
}

inline std::string strToLower(const std::string &str)
{
	std::string tmp;
	transform(str.begin(), str.end(), tmp.begin(), tolower);
	return tmp;
}
inline bool strCompare(const std::string& src1, const std::string& src2)
{
	std::string _str1 = strToLower(src1);
	std::string _str2 = strToLower(src2);
	return (_str1 == _str1);
}


//删除vector指定内容，并返回删除元素位置，没有删除 返回-1
template<typename T>
inline int RemoveVecElement(std::vector<T>& vec, T delelement)
{
	int pos = 0;
	for (auto iter = vec.begin(); iter != vec.end();pos++)
	{
		if (*iter == delelement)
		{
			iter = vec.erase(iter);
			return pos;
		}
		else
		{
			++iter;
		}
	}
	return -1;
}

//vecotr中是否包含某个元素
template<typename T>
inline int VecFind(std::vector<T>& vec, T findelement)
{
	int pos = 0;
	for (auto iter = vec.begin(); iter != vec.end(); pos++)
	{
		if (*iter == findelement)
		{
			return pos;
		}
		else
		{
			++iter;
		}
	}
	return -1;
}


inline std::string wstringToString(const std::wstring str)
{
	// wstring转string
	unsigned len = str.size() * 4;
	setlocale(LC_CTYPE, "");
	char *p = new char[len];
	wcstombs(p, str.c_str(), len);
	std::string str1(p);
	delete[] p;
	return str1;
}

// 需包含locale、string头文件、使用setlocale函数。
inline std::wstring stringToWstring(const std::string str)
{
	// string转wstring
	unsigned len = str.size() * 2;// 预留字节数
	setlocale(LC_CTYPE, "");     //必须调用此函数
	wchar_t *p = new wchar_t[len];// 申请一段内存存放转换后的字符串
	mbstowcs(p, str.c_str(), len);// 转换
	std::wstring str1(p);
	delete[] p;// 释放申请的内存
	return str1;
}