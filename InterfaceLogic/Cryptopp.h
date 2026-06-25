#pragma once

#include "files.h"
#include "default.h"
#include <Windows.h>

using namespace CryptoPP;
#pragma comment(lib, "..\\cryptopp\\lib\\cryptlib.lib") 

//加密密钥
const int MAX_PHRASE_LENGTH = 250;
char g_passPhrase[MAX_PHRASE_LENGTH] =
"!@#WWWLLLSSSCCC_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789abcdefghijklmnopqrstuvwxyz";

void EncryptLocalFile(const char *in, const char *out, const char *passPhrase);
void DecryptLocalFile(const char *in, const char *out, const char *passPhrase);

//文件加密处理
void EncryptLocalFile(const char *in, const char *out, const char *passPhrase)
{
	FileSource f(in, true, new DefaultEncryptorWithMAC(passPhrase, new FileSink(out)));
}

//文件解密处理
void DecryptLocalFile(const char *in, const char *out, const char *passPhrase)
{
	FileSource f(in, true, new DefaultDecryptorWithMAC(passPhrase, new FileSink(out)));
}
