
/*
Base64 translates 24 bits into 4 ASCII characters at a time. First,
3 8-bit bytes are treated as 4 6-bit groups. Those 4 groups are
translated into ASCII characters. That is, each 6-bit number is treated
as an index into the ASCII character array.

If the final set of bits is less 8 or 16 instead of 24, traditional base64
would add a padding character. However, if the length of the data is
known, then padding can be eliminated.

One difference between the "standard" Base64 is two characters are different.
See RFC 4648 for details.
This is how we end up with the Base64 URL encoding.
*/

#pragma once

#include <string>
#include <vector>
#include <mutex>
#include <Windows.h>
#include <tchar.h>

#include "openssl/rsa.h"
#include "openssl/pem.h"

#pragma comment(lib, "libcrypto.lib")
#pragma comment(lib, "libssl.lib")
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "ws2_32.lib")

const static char base64UrlAlphabet[] = 
{
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
	'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
	'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
	'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
	'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '-', '_'
};

// 对用户密码进行加密的过程：获取rsa加密公钥->获取用户密码明文->基于OpenSSL的rsa加密->Url安全的64加密
class Base64UrlSafe
{
public:
	static Base64UrlSafe& getInstance();
	~Base64UrlSafe();
	// Url安全的64加解密算法
	std::string base64Decode(const std::string& in);
	std::string base64Encode(const std::string& in);	
	// 基于OpenSSL的rsa加密 
	std::string encodeRSAKeyFile(const std::string& strPemFileName, const std::string& strData);

private:
	Base64UrlSafe();
};

