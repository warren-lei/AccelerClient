#include "stdafx.h"
#include <base/command_line.h>
#include <base/file_path.h>
#include <base/path_service.h>
#include "CCircleProgressUI.h"
#include "CRingUI.h"
#include "ProcessStarter.h"
#include "util.h"

namespace
{
	void InitResource()
	{
#ifdef _DEBUG
		CPaintManagerUI::SetResourceType(UILIB_FILE);
		//CPaintManagerUI::SetResourceType(UILIB_ZIPRESOURCE);
#else
		CPaintManagerUI::SetResourceType(UILIB_ZIPRESOURCE);
		//CPaintManagerUI::SetResourceType(UILIB_FILE);
#endif

#ifdef _DEBUG
		std::wstring resource_path = util::GetCurrentProcessRootDir();
		resource_path = resource_path.substr(0, resource_path.rfind(L"\\"));
		resource_path += L"\\Release\\";
		CDuiString strResourcePath = resource_path.c_str();
#else
		CDuiString strResourcePath = CPaintManagerUI::GetInstancePath();
#endif
		switch (CPaintManagerUI::GetResourceType())
		{
		case UILIB_FILE: {
			strResourcePath += _T("skin\\");
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			break;
		}
		case UILIB_RESOURCE: {
			strResourcePath += _T("skin\\");
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			CResourceManager::GetInstance()->LoadResource(_T("IDR_RES"), _T("xml"));
			break;
		}
		case UILIB_ZIP: {
			strResourcePath += _T("skin\\");
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			CPaintManagerUI::SetResourceZip(_T("skin.zip"), true);
			break;
		}
		case UILIB_ZIPRESOURCE: {
			/*	strResourcePath += _T("skin\\");
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			*/
			HRSRC hResource = ::FindResource(CPaintManagerUI::GetResourceDll(), _T("IDR_ZIPRES"), _T("ZIPRES"));

			if (hResource != NULL)
			{
				DWORD dwSize = 0;
				HGLOBAL hGlobal = ::LoadResource(CPaintManagerUI::GetResourceDll(), hResource);
				if (hGlobal != NULL)
				{
					dwSize = ::SizeofResource(CPaintManagerUI::GetResourceDll(), hResource);
					if (dwSize > 0)
					{
						CPaintManagerUI::SetResourceZip((LPBYTE)::LockResource(hGlobal), dwSize);
					}
				}
				::FreeResource(hResource);
			}

			break;
		}
		}
	}

	// 初始化日志系统
	bool InitLoggingSystem()
	{
		using namespace logging;

		std::wstring logPath = util::GetCurrentProcessRootDir();
		logPath += L"\\log\\client.log";

		// 默认不开启错误对话框
		SetShowErrorDialogs(false);

		// release下通过命令行--enable-dcheck控制是否显示错误对话框.
		DcheckState dcheck_state = CommandLine::ForCurrentProcess()->HasSwitch("enable -debug check") ?
			ENABLE_DCHECK_FOR_NON_OFFICIAL_RELEASE_BUILDS :
			DISABLE_DCHECK_FOR_NON_OFFICIAL_RELEASE_BUILDS;

		// 通过命令行控制是否输出到系统日志系统上面.
		LoggingDestination destination = CommandLine::ForCurrentProcess()->HasSwitch("enable -debug log") ?
			LOG_TO_BOTH_FILE_AND_SYSTEM_DEBUG_LOG :
			LOG_ONLY_TO_FILE;

		// 追加模式
		bool succeed = InitLogging(logPath.c_str(),
			destination, LOCK_LOG_FILE, APPEND_TO_OLD_LOG_FILE, dcheck_state, 1024 * 1024);

		SetMinLogLevel(LOG_VERBOSE);

		return succeed;
	}

	// 在这里注册我们自定义的UI组件
	void RegisterCustomUIControl()
	{
		REGIST_DUICONTROL(CRingUI);
		REGIST_DUICONTROL(CCircleProgressUI);
	}
}  // namespace

ProcessStarter::ProcessStarter(HINSTANCE instance)
	: m_hInstance(instance)
{
	//AccelerNetwork_createInstance();
	VaieeNet_createInstance();
}

ProcessStarter::~ProcessStarter()
{
}

int ProcessStarter::getRouteDbCreatedDays()
{
	time_t nowTime;
	nowTime = time(NULL); //获取当前系统时间戳，精确到秒

	TCHAR routeCreateTime[100] = L"";
	GetPrivateProfileString(L"route_create_time", L"timestamp", L"", routeCreateTime, 100, util::GetUserConfigPath().c_str());

	int createTime = _wtoi(routeCreateTime);
	int timeInterval = (int)nowTime - createTime;
	int dayInterval = timeInterval / (3600 * 24);

	return dayInterval;
}

void ProcessStarter::modifyUACLevel()
{
	try
	{
		const wstring systemUACRegPath = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System";
		winreg::RegKey key{ HKEY_LOCAL_MACHINE, systemUACRegPath };

		key.Open(HKEY_LOCAL_MACHINE, systemUACRegPath);
		DWORD consentPromptBehaviorAdminVaule = key.GetDwordValue(L"ConsentPromptBehaviorAdmin");
		DWORD promptOnSecureDesktopValue = key.GetDwordValue(L"PromptOnSecureDesktop");


		if (consentPromptBehaviorAdminVaule == 0 && promptOnSecureDesktopValue == 0)
		{
			int lpRet = MessageBox(NULL, L"系统UAC权限过低，无法运行此程序，点击确定提升UAC权限", L"温馨提示", MB_OKCANCEL);

			if (lpRet == IDCANCEL)
			{
				return;
			}
			else if (lpRet == IDOK)
			{
				key.SetDwordValue(_T("ConsentPromptBehaviorAdmin"), 5);
				key.SetDwordValue(_T("PromptOnSecureDesktop"), 1);

				MessageBox(NULL, L"UAC权限提升成功，如果无法进行加速，请重启电脑再进行尝试！", L"温馨提示", MB_OK);
			}
		}
	}
	catch (const std::exception& e)
	{
		VLOG(0) << "modify UAC level reg failed," << e.what();
	}

}

void ProcessStarter::modifyWinAccReg()
{
	try
	{
		//修正注册表
		const wstring rasManRegPath = L"SYSTEM\\CurrentControlSet\\Services\\RasMan\\Parameters";
		winreg::RegKey rasManKey{ HKEY_LOCAL_MACHINE, rasManRegPath };
		rasManKey.Open(HKEY_LOCAL_MACHINE, rasManRegPath);
		rasManKey.SetDwordValue(_T("ProhibitIPSec"), 1);
		rasManKey.SetDwordValue(_T("AllowL2TPWeakCrypto"), 0);
		rasManKey.SetDwordValue(_T("AllowPPTPWeakCrypto"), 0);

		const wstring policyAgentRegPath = L"SYSTEM\\CurrentControlSet\\Services\\PolicyAgent";
		winreg::RegKey policyAgentKey{ HKEY_LOCAL_MACHINE, policyAgentRegPath };
		policyAgentKey.Open(HKEY_LOCAL_MACHINE, policyAgentRegPath);
		policyAgentKey.SetDwordValue(_T("AssumeUDPEncapsulationContextOnSendRule"), 2);
	}
	catch (const std::exception& e)
	{
		VLOG(0) << "modify UAC level reg failed," << e.what();
	}
}

void ProcessStarter::EarlyInitialization()
{
	modifyUACLevel();

	HRESULT hr = ::CoInitialize(NULL);

	// 这里很早时机把路径拿到，就不会出现线程问题.
	wstring exePath = util::GetCurrentProcessRootDir();
	util::GetUserConfigPath();
 
	//删除自动更新包
	TCHAR autoInstallPath[1024] = _T("");
	memset(autoInstallPath, 0, sizeof(autoInstallPath));
	_tcscpy(autoInstallPath, exePath.c_str());
	_tcscat(autoInstallPath, _T("\\Installer.exe"));

	if (DeleteFile(autoInstallPath) != 0)
	{
		printf("delete file success.\n");
	}
	else
	{
		printf("delete file failed.\n");
	}

	InitLoggingSystem();

	// 判断本地数据库文件是否存在，不存在则将route_version置为0，重新拉取路由表
	// 计算路由表数据库创建的时间，如果大于7天，将route_version置为0，重新拉取路由表
	ifstream infoIniFile((exePath + L"\\vaiee.db").c_str());
	if (!infoIniFile.good() || getRouteDbCreatedDays() >= 7)
	{
		WritePrivateProfileString(L"route_version", L"version", L"0", util::GetUserConfigPath().c_str());
	}

	// 创建防火墙入站/出站规则
	util::FireWallInfo info =
	{
	  L"vaiee",
	  L"V速智能加速器防火墙规则",
	  util::GetCurrentImagePath()
	};
	util::CreateFireWallRules(info);

	// 初始化UI管理器
	DuiLib::CPaintManagerUI::SetInstance(this->m_hInstance);

	// 初始化DuiLib资源
	InitResource();

	// 注册我们自定义的UI组件
	RegisterCustomUIControl();
	
	modifyWinAccReg();
}

void ProcessStarter::PreCreateThreads()
{
}

// 线程池已经创建
void ProcessStarter::ThreadsStarted()
{

}

// 表示将要开启消息循环
void ProcessStarter::PreMainMessageLoopRun()
{
	m_loginWindow.reset(new CLoginWnd());
	m_loginWindow->Create(NULL, g_wVersionName.c_str(), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);
	m_loginWindow->CenterWindow();
	m_loginWindow->ShowWindow();
}

void ProcessStarter::MainMessageLoopQuit()
{
}

// 表示将要结束线程池
void ProcessStarter::ThreadsWillEnd()
{

}

void ProcessStarter::ProcessWillEixt()
{
	// 延后销毁主窗口，这样能让一些任务执行完，并且不会造成崩溃
	m_loginWindow.reset();
	// 销毁资源管理器
	CResourceManager::GetInstance()->Release();
	VaieeNet_releaseInstance();
	::OleUninitialize();
	::CoUninitialize();
}

bool ProcessStarter::Dispatch(const base::NativeEvent& event)
{
	// 这里是为了兼容DuiLib的消息处理
	MSG& msg = static_cast<MSG>(event);
	if (!CPaintManagerUI::TranslateMessage(&msg))
	{
		::TranslateMessage(&msg);
		try
		{
			::DispatchMessage(&msg);
		}
		catch (...)
		{
			DUITRACE(_T("EXCEPTION: %s(%d)\n"), __FILET__, __LINE__);
#ifdef _DEBUG
			throw "CPaintManagerUI::MessageLoop";
#endif
			return false;
		}
	}

	return true;
}