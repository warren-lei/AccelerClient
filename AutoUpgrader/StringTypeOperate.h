#pragma once

#include <string.h>
#include <string>
#include <vector>
#include <afxinet.h>
#include <tchar.h>
#include <assert.h>

#ifdef _UNICODE
typedef std::wstring	tstring;
#else
typedef std::string		tstring;
#endif

typedef std::vector<tstring> STRVECTOR;
typedef tstring::size_type STRPOS;
typedef ATL::CStringT< TCHAR, StrTraitMFC< TCHAR > > CString;

class StringTypeOperate
{
public:
	void charToTchar(const char * sourChar, TCHAR * destTchar);
	void charTowchar(const char *sourChar, wchar_t *destWchar, int size);
	void tcharToChar(const TCHAR * sourTchar, char * destChar);
	void byte2Hex(unsigned char bData, unsigned char hex[]);

	VOID UtiUNPACK(UCHAR * pSrc, UCHAR * pDest, SHORT len);
	VOID UtiPACK(const UCHAR * pSrc, UCHAR * pDest, SHORT len);

	int stringSplit(tstring strSrc, STRVECTOR& vecDest, TCHAR cSep);
	int utf8ToUnicode(const char* strSource, CString& strUnicode);
	int unicodeToUtf8(TCHAR* szUnicode, char* dest, int dstLen);
	int hexChar2value(char c);
	int hexToDecimal(const char* szHex, int len);

	static inline bool isBase64(unsigned char c);
	string base64Encode(unsigned char const* bytes_to_encode, unsigned int in_len);
	string base64Decode(std::string const& encoded_string);
	string stringToUTF8(const string& str);
	wstring asciiToUnicode(const std::string& str);
	wstring utf8ToUnicode(const char* src);
	wstring Utf8ToUnicode1(const char* strSource);
	string utf8ToGBK(const std::string& strUTF8);
	string wstringToString(const std::wstring str);
	wstring stringToWstring(const std::string str);

	char* unicode2Utf8(const char* unicode);
	char* ansi2Unicode(const char* str);
	wchar_t* ansiToUnicode(char *str);
	char* convertAnsiToUtf8(const char* str);

	int convUtf8ToUnicode(const char* strSource, CString& strUnicode);
	int convertUtf8ToAnsi(CString& strSource, char * strChAnsi);

	TCHAR* strRemov(TCHAR* dst, const TCHAR* src, TCHAR ch);

	bool strIsEmail(tstring& strEmail);

private:
	//static const std::string base64_chars;
};
