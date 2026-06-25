#include "stdafx.h"
#include "CrashReporter/Crashhandler.h"
#include "CrashReporter/CrashRpt.h"
#include "CrashReporter/CrashRptProbe.h"
#include "MyMessageBox.h"

int CALLBACK CrashCallback(CR_CRASH_CALLBACK_INFO* pInfo)
{
	// The application has crashed!  
	if (pInfo->nStage == CR_CB_STAGE_PREPARE)
	{
		LOG(ERROR) << "Stage after exception pointers've been retrieved.";
	}
	else
	{
		LOG(ERROR) << "The application has crashed! ";
		MessageBox(NULL, _T("V速意外地停止了工作，请尝试重启客户端。如果该问题频繁出现，请您通过客户端客服中心与我们联系！"), _T("错误信息"), 0);
	}
	
	// Return CR_CB_DODEFAULT to generate error report  
	return CR_CB_NOTIFY_NEXT_STAGE;// CR_CB_NOTIFY_NEXT_STAGE; //CR_CB_DODEFAULT;  
}

Crashhandler::Crashhandler()  //
{
	std::wstring exePath = util::GetCurrentProcessRootDir() + L"\\";

	CR_INSTALL_INFO info;
	memset(&info, 0, sizeof(CR_INSTALL_INFO));
	info.cb = sizeof(CR_INSTALL_INFO);
	info.pszAppName = _T("V速");
	info.pszAppVersion = g_wCurrentVersion.c_str();
	info.pszEmailSubject = _T("Vaiee Bug Reporter");
	info.pszEmailTo = _T("wanglei@vaiee.com");
	info.pszCrashSenderPath = exePath.c_str();
	info.uMiniDumpType = MINIDUMP_TYPE::MiniDumpNormal;
	info.dwFlags |= CR_INST_ALL_POSSIBLE_HANDLERS;
	info.dwFlags |= CR_INST_DONT_SEND_REPORT; //不发送崩溃文件，将dump文件存入用户本地
	info.pszUrl = _T(""); // URL for sending reports over HTTP.			

	wstring crashDir = exePath + L"coredump";
	info.pszErrorReportSaveDir = crashDir.c_str();

	if (EXIT_SUCCESS != crInstall(&info))
	{
		TCHAR errorMsg[512];
		crGetLastErrorMsg(errorMsg, 512);
		std::cerr << errorMsg;

		LOG(ERROR) << "rInstall failed, reaso: " << errorMsg;
	}

	crSetCrashCallback(CrashCallback, NULL);
	//crAddScreenshot2(CR_AS_MAIN_WINDOW | CR_AS_USE_JPEG_FORMAT, 95); // 崩溃时候屏幕截图
}


Crashhandler::~Crashhandler()
{
	crUninstall();
}
