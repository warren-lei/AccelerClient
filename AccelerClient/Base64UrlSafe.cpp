#include "stdafx.h"
#include "Base64UrlSafe.h"

Base64UrlSafe & Base64UrlSafe::getInstance()
{
	static Base64UrlSafe instance;
	return instance;
}

Base64UrlSafe::Base64UrlSafe()
{
}

Base64UrlSafe::~Base64UrlSafe()
{
}

std::string Base64UrlSafe::base64Encode(const std::string & in)
{
	std::string out;
	int val = 0, valb = -6;
	size_t len = in.length();
	unsigned int i = 0;
	for (i = 0; i < len; i++) {
		unsigned char c = in[i];
		val = (val << 8) + c;
		valb += 8;
		while (valb >= 0) {
			out.push_back(base64UrlAlphabet[(val >> valb) & 0x3F]);
			valb -= 6;
		}
	}
	if (valb > -6) {
		out.push_back(base64UrlAlphabet[((val << 8) >> (valb + 8)) & 0x3F]);
	}

	// 最后不足4位，补位符号'='
	int nBits = 4;
	int restNum = (int)out.size() % nBits;
	char laseChar = '=';
	for (int i = 0; restNum > 0 && i < nBits - restNum; i++)
	{
		out.push_back(laseChar);
	}

	return out;
}

std::string Base64UrlSafe::base64Decode(const std::string & in)
{
	std::string out;
	std::vector<int> T(256, -1);
	unsigned int i;
	for (i = 0; i < 64; i++) T[base64UrlAlphabet[i]] = i;

	int val = 0, valb = -8;
	for (i = 0; i < in.length(); i++) {
		unsigned char c = in[i];
		if (T[c] == -1) break;
		val = (val << 6) + T[c];
		valb += 6;
		if (valb >= 0) {
			out.push_back(char((val >> valb) & 0xFF));
			valb -= 8;
		}
	}
	return out;
}

std::string Base64UrlSafe::encodeRSAKeyFile(const std::string& strPemFileName, const std::string& strData)
{
	if (strPemFileName.empty() || strData.empty())
	{
		std::cout << "empty file" << std::endl;
		return "";
	}
	FILE* hPubKeyFile = NULL;
	if (fopen_s(&hPubKeyFile, strPemFileName.c_str(), "rb") || hPubKeyFile == NULL)
	{
		std::cout << "cannot open public key file" << std::endl;
		return "";
	}
	std::string strRet;
	RSA* pRSAPublicKey = RSA_new();
	if (PEM_read_RSA_PUBKEY(hPubKeyFile, &pRSAPublicKey, 0, 0) == NULL)
	{
		std::cout << "read public key failed" << std::endl;
		return "";
	}

	int nLen = RSA_size(pRSAPublicKey);
	char* pEncode = new char[nLen + 1];
	int ret = RSA_public_encrypt(strData.length(), (const unsigned char*)strData.c_str(), (unsigned char*)pEncode, pRSAPublicKey, RSA_PKCS1_PADDING);
	if (ret >= 0)
	{
		strRet = std::string(pEncode, ret);
	}
	delete[] pEncode;
	RSA_free(pRSAPublicKey);
	fclose(hPubKeyFile);
	CRYPTO_cleanup_all_ex_data();
	return strRet;
}
