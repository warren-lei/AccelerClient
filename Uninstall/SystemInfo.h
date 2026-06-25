#pragma once
#include<string>
#include <windows.h>
#include <nb30.h>
#pragma comment(lib, "netapi32.lib")

class SystemInfo
{
public:
	SystemInfo() {}
	~SystemInfo() {}

	void exeCPUID(DWORD veax);
	std::string getCPUType();
	std::string getSystemInfo();
	void tcharToChar(const TCHAR * sourTchar, char * destChar);
	int getMac(char * mac);
};