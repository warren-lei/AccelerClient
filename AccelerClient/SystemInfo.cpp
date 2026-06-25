#include "stdafx.h"
#include "SystemInfo.h"
#include "RegisterOperation.h"
#include <Iphlpapi.h>
#include "base/logging.h"
#include "Encrypt.h"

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
	//TCHAR sysVersion[1024] = _T("");
	TCHAR systemVersion[100] = _T("");
	TCHAR systemCategory[100] = _T("");

	const wstring systemUACRegPath = L"SOFTWARE\\Microsoft\\Windows Desktop Search";
	winreg::RegKey key{ HKEY_LOCAL_MACHINE, systemUACRegPath };
	key.Open(HKEY_LOCAL_MACHINE, systemUACRegPath);
	wstring sysVersion = key.GetStringValue(L"Version");

	//m_reg.ReadValue(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\Microsoft\\Windows Desktop Search"), _T("Version"), sysVersion, _T("0"), TRUE);

	for (size_t i = 0; i < sysVersion.size(); i++)
	{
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

	TCHAR systemInformation[100] = { 0 };
	char cSysInfo[100] = "";
	//系统信息，如10.0	x64(windows10 64位)
	wsprintf(systemInformation, _T("windows"));
	lstrcat(systemInformation, systemVersion);
	lstrcat(systemInformation, _T("x"));
	lstrcat(systemInformation, systemCategory);
	tcharToChar(systemInformation, cSysInfo);

	return cSysInfo;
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


std::string SystemInfo::getLocalIpAddress()
{
	char hostname[256] = { 0 };
	WSADATA wsaData;
	char ip[128] = { 0 };

	// 调用Windows Sockets DLL
	if (WSAStartup(MAKEWORD(2, 1), &wsaData))
	{
		printf("Winsock无法初始化!\n");
		VLOG(2) << "init Winsock failed!";
		WSACleanup();
		return 0;
	}

	if (gethostname(hostname, sizeof(hostname)) == 0)
	{
		// 结构
		struct hostent * pHost;
		pHost = gethostbyname(hostname);
		// 只取主网卡 ip
		BYTE *p;
		p = (BYTE *)pHost->h_addr;
		sprintf(ip, "%d.%d.%d.%d", p[0], p[1], p[2], p[3]);
	}

	VLOG(0) << "local ip: " << (std::string)ip;
	return (std::string)ip;
}

std::string SystemInfo::getDefaultGateway()
{
	//PIP_ADAPTER_INFO结构体指针存储本机网卡信息
	PIP_ADAPTER_INFO pIpAdapterInfo;
	PIP_ADAPTER_INFO pAdapter = NULL;

	//得到结构体大小,用于GetAdaptersInfo参数
	unsigned long stSize = sizeof(IP_ADAPTER_INFO);
	pIpAdapterInfo = (IP_ADAPTER_INFO *)HeapAlloc(GetProcessHeap(), 0, stSize);

	int nRel = GetAdaptersInfo(pIpAdapterInfo, &stSize);

	if (ERROR_BUFFER_OVERFLOW == nRel)
	{
		delete pIpAdapterInfo;
		//重新申请内存空间用来存储所有网卡信息
		pIpAdapterInfo = (PIP_ADAPTER_INFO)new BYTE[stSize];
		nRel = GetAdaptersInfo(pIpAdapterInfo, &stSize);
		VLOG(3) << "get adapter info failed, get again";
	}

	std::string dGateway = "";

	if (ERROR_SUCCESS == nRel)
	{
		pAdapter = pIpAdapterInfo;
		//可能有多网卡,因此通过循环去判断
		while (pAdapter)
		{
			//可能网卡有多IP,因此通过循环去判断
			IP_ADDR_STRING *pIpAddrString = &(pAdapter->IpAddressList);
			while (pIpAddrString)
			{
				dGateway = pAdapter->GatewayList.IpAddress.String;
				if (strcmp(pAdapter->Description, "TAP-Win32 Adapter V9") != 0 && dGateway.compare("0.0.0.0") != 0)
				{
					//VLOG(0) << "get default getway, end loop.";
					goto endLoop;
				}

				pIpAddrString = pIpAddrString->Next;
			} 

			pAdapter = pAdapter->Next;
		}
	}

endLoop:
	if (pIpAdapterInfo)
	{
		HeapFree(GetProcessHeap(), 0, pIpAdapterInfo);
	}

	return dGateway;
}

void SystemInfo::beginCheckService()
{
	vector<tstring> szServiceNames_w;
	vector<tstring> szServiceNames;
	vector<tstring> szServiceFullNames;
	szServiceNames.push_back(_T("PolicyAgent"));
	szServiceNames.push_back(_T("IKEEXT"));
	szServiceNames.push_back(_T("EventLog"));
	szServiceNames.push_back(_T("SstpSvc"));
	szServiceNames.push_back(_T("TapiSrv"));
	szServiceNames.push_back(_T("RasMan"));
	szServiceNames.push_back(_T("RasAuto"));
	szServiceNames.push_back(_T("FDResPub"));
	szServiceNames.push_back(_T("SSDPSRV"));
	szServiceNames.push_back(_T("upnphost"));
	szServiceNames.push_back(_T("Netman"));
	szServiceNames.push_back(_T("Dhcp"));

	szServiceFullNames.push_back(_T("IPsec Policy Agent"));
	szServiceFullNames.push_back(_T("IKE and AuthIP IPsec Keying Modules"));
	szServiceFullNames.push_back(_T("Windows Event Log"));
	szServiceFullNames.push_back(_T("Secure Socket Tunneling Protocol Service"));
	szServiceFullNames.push_back(_T("Telephony"));
	szServiceFullNames.push_back(_T("Remote Access Connection Manager"));
	szServiceFullNames.push_back(_T("Remote Access Auto Connection Manager"));
	szServiceFullNames.push_back(_T("Function Discovery Resource Publication"));
	szServiceFullNames.push_back(_T("SSDP Discovery"));
	szServiceFullNames.push_back(_T("UPnP Device Host"));
	szServiceFullNames.push_back(_T("Network Connections"));
	szServiceFullNames.push_back(_T("DHCP Client"));

	SC_HANDLE schSCManager;
	// 打开 SCM     
	schSCManager = OpenSCManager(
		NULL,                    // local machine      
		NULL,                    // ServicesActive database      
		SC_MANAGER_ALL_ACCESS);  // full access rights   

	for (size_t i = 0; i < szServiceFullNames.size(); i++)
	{
		int iret = startNeededService(schSCManager, szServiceNames.at(i).c_str());
		if (iret != 1 && iret != 2)
		{
			szServiceNames_w.push_back(szServiceFullNames.at(i).c_str());
		}
	}
	Sleep(1000);

	if (szServiceNames_w.size() == 0)
	{
		TCHAR statementdata[10] = _T("");
	}
	else
	{
		for (size_t i = 0; i < szServiceNames_w.size(); i++)
		{
			VLOG(0) << szServiceNames_w[i] << " does not start.";
		}
	}
}

//系统服务检测：开启必要的服务
int SystemInfo::startNeededService(SC_HANDLE hSC, LPCTSTR szServiceName)
{
	// 打开www服务。
	SC_HANDLE hSvc = ::OpenService(hSC, szServiceName,
		SERVICE_CHANGE_CONFIG | SERVICE_START | SERVICE_QUERY_STATUS | SERVICE_STOP);
	if (hSvc == NULL)
	{
		LOG(ERROR) << "open service failed, the sc handle is null";
		return 0;
	}
	// 获得服务的状态
	SERVICE_STATUS status;
	if (::QueryServiceStatus(hSvc, &status) == FALSE)
	{
		::CloseServiceHandle(hSvc);
		LOG(ERROR) << "query service failed, close service handle";
		return 0;
	}

	if (status.dwCurrentState == SERVICE_STOPPED)
	{
		// 启动服务
		BOOL bRet = ChangeServiceConfig(
			hSvc,        // handle of service     
			SERVICE_NO_CHANGE, // service type: no change     
			SERVICE_AUTO_START,  // service start type     --  将服务的启动类型设置为自动启动  
			SERVICE_NO_CHANGE, // error control: no change     
			NULL,              // binary path: no change     
			NULL,              // load order group: no change     
			NULL,              // tag ID: no change     
			NULL,              // dependencies: no change     
			NULL,              // account name: no change     
			NULL,              // password: no change     
			NULL);

		if (!bRet)            // display name: no change    
		{
			::CloseServiceHandle(hSvc);
			return 0;
		}
		else
		{
			;
		}

		if (::StartService(hSvc, NULL, NULL) == FALSE)
		{
			::CloseServiceHandle(hSvc);
			return 0;
		}
		// 等待服务启动
		while (::QueryServiceStatus(hSvc, &status))
		{
			::Sleep(status.dwWaitHint);
			if (status.dwCurrentState == SERVICE_RUNNING)
			{
				printf("%ls  开启成功 \r\n", szServiceName);
				::CloseServiceHandle(hSvc);
				return 1;
			}
		}
	}
	else
	{
		printf("%ls  已经开启  \r\n ", szServiceName);
		return 2;
	}

	::CloseServiceHandle(hSvc);
	return 0;
}