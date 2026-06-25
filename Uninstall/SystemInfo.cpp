#include "stdafx.h"
#include "SystemInfo.h"
#include "SEA_Reg_Op.H"

typedef BOOL(WINAPI *LPFN_ISWOW64PROCESS) (HANDLE, PBOOL);
LPFN_ISWOW64PROCESS fnIsWow64Process_1;
BOOL bIsWow64 = FALSE;

//CPU相关，用来存储信息
DWORD deax;
DWORD debx;
DWORD decx;
DWORD dedx;

void SystemInfo::exeCPUID(DWORD veax)
{
	__asm
	{
		mov eax, veax
		cpuid
		mov deax, eax
		mov debx, ebx
		mov decx, ecx
		mov dedx, edx
	}
}

std::string SystemInfo::getCPUType()
{
	const DWORD id = 0x80000002; //从0x80000002开始,到0x80000004结束
	char CPUType[49];//用来存储CPU型号信息
	memset(CPUType, 0, sizeof(CPUType));//初始化数组

	for (DWORD t = 0; t < 3; t++)
	{
		exeCPUID(id + t);
		//每次循环结束,保存信息到数组
		memcpy(CPUType + 16 * t + 0, &deax, 4);
		memcpy(CPUType + 16 * t + 4, &debx, 4);
		memcpy(CPUType + 16 * t + 8, &decx, 4);
		memcpy(CPUType + 16 * t + 12, &dedx, 4);
	}

	return std::string(CPUType);
}

std::string SystemInfo::getSystemInfo()
{
	TCHAR sysVersion[1024] = _T("");
	TCHAR systemVersion[100] = _T("");
	TCHAR systemCategory[100] = _T("");
	m_reg.ReadValue(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\Microsoft\\Windows Desktop Search"), _T("Version"), sysVersion, _T("0"), TRUE);
	int num = 0;
	for (int i = 0; i < lstrlen(sysVersion); i++)
	{
		if (sysVersion[i] == '.')
		{
			num++;
		}
		if (num == 2)
		{
			break;
		}
		systemVersion[i] = sysVersion[i];
	}

	fnIsWow64Process_1 = (LPFN_ISWOW64PROCESS)GetProcAddress(
		GetModuleHandle(TEXT("kernel32")), "IsWow64Process");

	if (NULL != fnIsWow64Process_1)
	{
		if (!fnIsWow64Process_1(GetCurrentProcess(), &bIsWow64))
		{

		}
	}
	if (bIsWow64 == FALSE)
	{
		lstrcpy(systemCategory, _T("32"));
	}
	else
	{
		lstrcpy(systemCategory, _T("64"));
	}

	TCHAR systemInformation[] = _T("");
	char cSysInfo[100] = "";
	//系统信息，如10.0	x64(windows10 64位)
	wsprintf(systemInformation, _T("windows"));
	lstrcat(systemInformation, systemVersion);
	lstrcat(systemInformation, _T("x"));
	lstrcat(systemInformation, systemCategory);
	tcharToChar(systemInformation, cSysInfo);

	return cSysInfo;
}

void SystemInfo::tcharToChar(const TCHAR * sourTchar, char * destChar)
{
	int iLength;
	//获取字节长度   
	iLength = WideCharToMultiByte(CP_ACP, 0, sourTchar, -1, NULL, 0, NULL, NULL);
	//将tchar值赋给_char    
	WideCharToMultiByte(CP_ACP, 0, sourTchar, -1, destChar, iLength, NULL, NULL);
}

int SystemInfo::getMac(char * mac)
{
	NCB ncb;
	typedef struct _ASTAT_
	{
		ADAPTER_STATUS   adapt;
		NAME_BUFFER   NameBuff[30];
	}ASTAT, *PASTAT;

	ASTAT Adapter;

	typedef struct _LANA_ENUM
	{
		UCHAR   length;
		UCHAR   lana[MAX_LANA];
	}LANA_ENUM;

	LANA_ENUM lana_enum;
	UCHAR uRetCode;
	memset(&ncb, 0, sizeof(ncb));
	memset(&lana_enum, 0, sizeof(lana_enum));
	ncb.ncb_command = NCBENUM;
	ncb.ncb_buffer = (unsigned char *)&lana_enum;
	ncb.ncb_length = sizeof(LANA_ENUM);
	uRetCode = Netbios(&ncb);

	if (uRetCode != NRC_GOODRET)
		return uRetCode;

	for (int lana = 0; lana < lana_enum.length; lana++)
	{
		ncb.ncb_command = NCBRESET;
		ncb.ncb_lana_num = lana_enum.lana[lana];
		uRetCode = Netbios(&ncb);
		if (uRetCode == NRC_GOODRET)
			break;
	}

	if (uRetCode != NRC_GOODRET)
		return uRetCode;

	memset(&ncb, 0, sizeof(ncb));
	ncb.ncb_command = NCBASTAT;
	ncb.ncb_lana_num = lana_enum.lana[0];
	strcpy((char*)ncb.ncb_callname, "*");
	ncb.ncb_buffer = (unsigned char *)&Adapter;
	ncb.ncb_length = sizeof(Adapter);
	uRetCode = Netbios(&ncb);

	if (uRetCode != NRC_GOODRET)
		return uRetCode;

	sprintf(mac, "%02X:%02X:%02X:%02X:%02X:%02X",
		Adapter.adapt.adapter_address[0],
		Adapter.adapt.adapter_address[1],
		Adapter.adapt.adapter_address[2],
		Adapter.adapt.adapter_address[3],
		Adapter.adapt.adapter_address[4],
		Adapter.adapt.adapter_address[5]);

	return 0;
}