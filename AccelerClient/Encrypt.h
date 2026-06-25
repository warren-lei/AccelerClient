#pragma once

namespace encrypt
{
	// 加密前先初始化
	void Init();

	// 加密
	void EncryptData(LPCTSTR str, TCHAR* data);

	// 解密
	void DecryptData(LPCTSTR str, TCHAR* data);

	std::wstring EncryptData(LPCTSTR str);

	std::wstring DecryptData(LPCTSTR str);
}