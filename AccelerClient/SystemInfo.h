#pragma once
#include<string>
#include <windows.h>
#include <nb30.h>

#pragma comment(lib, "Iphlpapi.lib")
#pragma comment(lib, "netapi32.lib")

class SystemInfo
{
public:
	SystemInfo() {}
	~SystemInfo() {}

	std::string getCPUType();
	std::string getSystemInfo();
	int getMac(char * mac);
	std::string getLocalIpAddress();
	std::string getDefaultGateway();

	void beginCheckService();
	int startNeededService(SC_HANDLE hSC, LPCTSTR szServiceName);

private:
	void exeCPUID(DWORD veax);
};