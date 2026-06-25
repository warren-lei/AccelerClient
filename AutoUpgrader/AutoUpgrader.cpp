// install.cpp : 定义应用程序的入口点。
//

#include "stdafx.h"
#include "AutoUpgrader.h"
#include  "MainWnd.h"

#include <atlstr.h>
#include <TlHelp32.h>

void LoadDll(LPCTSTR lpDllName,LPCTSTR rscName)
{
	TCHAR szPath[MAX_PATH];
	TCHAR szFileName[MAX_PATH];
	SHGetFolderPath(NULL,CSIDL_SYSTEM,NULL,SHGFP_TYPE_CURRENT,szPath);
	wsprintf(szFileName,_T("%s\\%s"),szPath,lpDllName);
	
	HRSRC hSrc = FindResource(NULL,rscName,_T("DLL"));
	if(!hSrc)
	{
		return;
	}
	HGLOBAL hGlobal = LoadResource(NULL,hSrc);
	if(!hGlobal)
	{
		return;
	}
	LPVOID lpRes = LockResource(hGlobal);
	if(!lpRes)
	{
		FreeResource(hGlobal);
		return;
	}
	DWORD dwSize = SizeofResource(NULL,hSrc);
	HANDLE hResFile = CreateFile(szFileName,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,0,NULL);
	if(!hResFile)
	{
		return ;
	}
	DWORD dwExportSize;
	if(!WriteFile(hResFile,lpRes,dwSize,&dwExportSize,NULL))
	{
		CloseHandle(hResFile);
		return;
	}
	CloseHandle(hResFile);
	FreeResource(hGlobal);
	return;
}

void InitResource()
{
#ifdef _DEBUG
	CPaintManagerUI::SetResourceType(UILIB_FILE);
	//CPaintManagerUI::SetResourceType(UILIB_ZIPRESOURCE);
#else
	CPaintManagerUI::SetResourceType(UILIB_ZIPRESOURCE);
	//CPaintManagerUI::SetResourceType(UILIB_FILE);
#endif
	
	CDuiString strResourcePath = CPaintManagerUI::GetInstancePath();

	switch(CPaintManagerUI::GetResourceType())
	{
		case UILIB_FILE:
		{
			strResourcePath += _T("skin\\");	
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			break;
		}
		case UILIB_RESOURCE:
		{
			strResourcePath += _T("skin\\");			
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			CResourceManager::GetInstance()->LoadResource(_T("IDR_RES"),_T("xml"));
			break;
		}
		case UILIB_ZIP:
		{
			strResourcePath += _T("skin\\");
			CPaintManagerUI::SetResourcePath(strResourcePath.GetData());
			CPaintManagerUI::SetResourceZip(_T("skin.zip"),true);
			break;
		}
		case UILIB_ZIPRESOURCE:
		{
			HRSRC hResource = ::FindResource(CPaintManagerUI::GetResourceDll(),_T("IDR_ZIPRES"),_T("ZIPRES"));

			if(hResource != NULL)
			{
				DWORD dwSize = 0;	
				HGLOBAL hGlobal = ::LoadResource(CPaintManagerUI::GetResourceDll(),hResource);
				if(hGlobal != NULL)
				{
					dwSize = ::SizeofResource(CPaintManagerUI::GetResourceDll(),hResource);
					if(dwSize > 0)
					{
						CPaintManagerUI::SetResourceZip((LPBYTE)::LockResource(hGlobal),dwSize);	
					}
				}
				::FreeResource(hResource);
			}

			break;
		}
	}
}

//kill进程from名字
BOOL KillProcessFromName(CString strProcessName)
{
	//创建进程快照(TH32CS_SNAPPROCESS表示创建所有进程的快照)
	HANDLE hSnapShot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	//PROCESSENTRY32进程快照的结构体
	PROCESSENTRY32 pe;

	//实例化后使用Process32First获取第一个快照的进程前必做的初始化操作
	pe.dwSize = sizeof(PROCESSENTRY32);


	//下面的IF效果同:
	//if(hProcessSnap == INVALID_HANDLE_VALUE)   无效的句柄
	if (!Process32First(hSnapShot, &pe))
	{
		return FALSE;
	}

	//将字符串转换为小写
	strProcessName.MakeLower();

	//如果句柄有效  则一直获取下一个句柄循环下去
	while (Process32Next(hSnapShot, &pe))
	{

		//pe.szExeFile获取当前进程的可执行文件名称
		CString scTmp = pe.szExeFile;


		//将可执行文件名称所有英文字母修改为小写
		scTmp.MakeLower();

		//比较当前进程的可执行文件名称和传递进来的文件名称是否相同
		//相同的话Compare返回0
		if (!scTmp.Compare(strProcessName))
		{

			//从快照进程中获取该进程的PID(即任务管理器中的PID)
			DWORD dwProcessID = pe.th32ProcessID;
			HANDLE hProcess = ::OpenProcess(PROCESS_TERMINATE, FALSE, dwProcessID);
			::TerminateProcess(hProcess, 0);
			CloseHandle(hProcess);
			return TRUE;
		}
		scTmp.ReleaseBuffer();
	}
	strProcessName.ReleaseBuffer();
	return FALSE;
}

//#pragma comment(linker, "/subsystem:console /entry:wWinMainCRTStartup")  

int APIENTRY _tWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPTSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
	int lpRet = MessageBox(NULL, L"检测到有版本更新，需要进行更新后才可以登录", L"更新提示", MB_OKCANCEL);

	if (0 == _tcslen(lpCmdLine) || lpRet == IDCANCEL)
	{
		//禁止双击启动
		//printf("%ls", lpCmdLine);
		return 0;
	}

	KillProcessFromName("vsu.exe");

	wstring infoIniPath = GetCurrentProcessRootDir() + L"\\config.ini";
	WritePrivateProfileString(L"update_info", L"update_url", lpCmdLine, infoIniPath.c_str());

	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	CPaintManagerUI::SetInstance(hInstance);
	InitResource();

	CMainWnd *pMain = new CMainWnd();
	if(pMain == NULL) return 0;
	pMain->Create(NULL, _T("AutoUpgrader"), UI_WNDSTYLE_FRAME, WS_EX_WINDOWEDGE);
	pMain->CenterWindow();

	::ShowWindow(*pMain, SW_SHOW);
	CPaintManagerUI::MessageLoop();
	CResourceManager::GetInstance()->Release();

	::CoUninitialize();
	return 0; 
}

