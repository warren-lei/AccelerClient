#pragma once

#include <iostream>
#include <string>

#include "curl\curl.h"

#pragma comment(lib, "libcurl.lib")
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "wldap32.lib")

size_t OnWirteData(void* buffer, size_t size, size_t nmemb, void* lpVoid);
void SetExePath(std::string path);
int LibcurlPost(const std::string &strUrl, const std::string &Authorization, const std::string &strPost, std::string &strResponse, std::string& responseHeaderInfo);
int LibcurlGet(const std::string &strUrl, const char* authorization, std::string &strResponse, std::string& responseHeaderInfo);
int LibcurlPostJson(const std::string &strUrl, const char * authorization, const std::string &strPost, std::string &strResponse, std::string& responseHeaderInfo);
