#pragma once
#include<windows.h>
#include <string>
#include "Encrypt.h"

inline void WriteProFile(
	LPCTSTR lpAppName,
	LPCTSTR lpKeyName,
	LPCTSTR lpString,
	LPCTSTR lpFileName,
	bool isEncrypted = true)
{
	if (isEncrypted)
	{
		WritePrivateProfileString(lpAppName, lpKeyName, lpString, lpFileName);
	}
	else
	{
		WritePrivateProfileString(
			encrypt::EncryptData(lpAppName).c_str(),
			encrypt::EncryptData(lpKeyName).c_str(),
			encrypt::EncryptData(lpString).c_str(),
			lpFileName);
	}
}

inline std::wstring ReadProFile(
	LPCTSTR lpAppName,
	LPCTSTR lpKeyName,
	LPCTSTR lpDefault,
	DWORD nSize,
	LPCTSTR lpFileName,
	bool isEncrypted = true)
{
	TCHAR lpReturnedString[2048];

	if (isEncrypted)
	{
		GetPrivateProfileString(lpAppName, lpKeyName, lpDefault, lpReturnedString, nSize, lpFileName);
		
		return lpReturnedString;
	} 
	else
	{
		GetPrivateProfileString(
			encrypt::EncryptData(lpAppName).c_str(),
			encrypt::EncryptData(lpKeyName).c_str(),
			lpDefault,
			lpReturnedString,
			nSize,
			lpFileName);

		return encrypt::DecryptData(lpReturnedString);
	}
}