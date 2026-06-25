#pragma once

#include <chrono>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <icmpapi.h>
#include <string>
#include <windows.h>

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Iphlpapi.lib")

#define OEASYLOG_E printf

class PingProxy
{
public:
	const static int DEFAULT_PING_OUT_TIME = 5000; // 默认ping超时的返回值
	const static int DEFAULT_PING_TIME_OUT_THRESHOLD = 200;
	static DWORD getCurrentTime();

	PingProxy();
	~PingProxy();

	int pingIpAddress(const std::string &dstAddress, const std::string &srcAddress);

private:
	HANDLE m_hIcmpFile;
};
