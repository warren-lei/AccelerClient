#include "stdafx.h"
#include "SlideWnd.h"
#include "MainWnd.h"
#include "unzip.h"
#include <process.h>
#include <regex>
#include <io.h>
#include <atlstr.h>
#include "TestSlideWnd.h"
#include "DownloadProgress.h"

#include <wininet.h>
#pragma comment(lib, "wininet.lib")

CMainWnd::CMainWnd(void) 
	: m_statusMsg(NULL)
{
}

CMainWnd::~CMainWnd()
{
}

void CMainWnd::InitWindow()
{
	WindowImplBase::InitWindow();

	m_statusMsg = static_cast<CLabelUI*>(m_pm.FindControl(_T("status_label")));
	m_progressBar = static_cast<CProgressUI*>(m_pm.FindControl(_T("progress")));

    _beginthread(CMainWnd::setup, 0, this);
	setExePath();

}

LRESULT CMainWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;
	switch (uMsg)
	{
		case WM_USER_UPDATE_PROGRESSOR:
			lRes = OnUpdateProcessor(uMsg,wParam,lParam,bHandled);
			break;
		case WM_UPDATE_STATUS:
			lRes = OnUpdateStatus(uMsg, wParam, lParam, bHandled);
			break;
		default: break;
	}

	return lRes;
}

LRESULT CMainWnd::OnUpdateProcessor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if(wParam >= 99)
	{
		m_progressBar->SetValue(100);
	}
	else
	{
		m_progressBar->SetValue((int)wParam);
	}

	if (wParam == 101)
	{
		TCHAR installer[1024] = _T("");
		lstrcpy(installer, m_autograderPath);
		lstrcat(installer, _T("Installer.exe"));
		ShellExecute(NULL, NULL, installer, m_autograderPath, NULL, SW_SHOWNORMAL);
		Sleep(500);
		PostQuitMessage(0L);
	}

	return 0;
}

LRESULT CMainWnd::OnUpdateStatus(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	return 0;
}

void CMainWnd::Notify(TNotifyUI &msg)
{
	//禁止双击标题栏最大化窗口
	if (msg.sType == _T("windowsize"))
	{
		SendMessage(WM_SYSCOMMAND, SC_RESTORE, 0);
	}

	WindowImplBase::Notify(msg);
}

void CMainWnd::OnFinalMessage(HWND hWnd)
{
	WindowImplBase::OnFinalMessage(hWnd);
	PostQuitMessage(0);
	delete this;
}

bool CMainWnd::testDownloadFile()
{
	static std::wstring exePathDir;
	if (exePathDir.empty())
	{
		TCHAR exePath[MAX_PATH] = { 0 };
		::GetModuleFileName(NULL, exePath, sizeof(exePath));
		exePathDir = exePath;
		exePathDir = exePathDir.substr(0, exePathDir.rfind(L"\\"));
	}

	wstring infoIniPath = exePathDir + L"\\config.ini";
	TCHAR tUpdateUrl[1024] = L"";
	GetPrivateProfileString(L"update_info", L"update_url", L"", tUpdateUrl, 100, infoIniPath.c_str());

	wstring updateUrl = tUpdateUrl;
	size_t lastOf = updateUrl.find_last_of('/');
	wstring updateName = L"";

	if (lastOf != wstring::npos)
	{
		updateName = updateUrl.substr(lastOf + 1, updateUrl.size());
	}

	if (updateName.empty() || updateName == L"")
	{
		printf("update filename is empty\n");
		m_statusMsg->SetText(_T("更新失败：无效的更新链接!"));
		return false;
	}

	TCHAR tUpdater[1024] = _T("");

	lstrcpy(tUpdater, m_autograderPath);
	lstrcat(tUpdater, updateName.c_str());
	
	DownloadProgress progress;
	IBindStatusCallback* callback = (IBindStatusCallback*)&progress;

	HWND hWnd = GetHWND();
	progress.setHWND(hWnd);
	HRESULT res = URLDownloadToFile(NULL, updateUrl.c_str(), tUpdater, 0, static_cast<IBindStatusCallback*>(&progress));

	bool isDowloadSuccess = false;
	if (S_OK == res)
	{
		printf("Ok\n");
		isDowloadSuccess = true;
	}
	else if (E_OUTOFMEMORY == res)
	{
		printf("Buffer length invalid, or insufficient memory\n");
		m_statusMsg->SetText(_T("更新失败：内存不足!"));
	}
	else if (res == INET_E_DOWNLOAD_FAILURE)
	{
		printf("URL is invalid\n");
		m_statusMsg->SetText(_T("更新失败：下载地址无效!"));
	}
	else if (res == INET_E_RESOURCE_NOT_FOUND)
	{
		m_statusMsg->SetText(_T("更新失败：系统无法找到指定资源!"));
	}
	else if (res == INET_E_UNKNOWN_PROTOCOL)
	{
		m_statusMsg->SetText(_T("更新失败：无效的更新链接!"));
	}
	else
	{
		printf("URL is invalid\n");
		m_statusMsg->SetText(_T("更新失败：未知原因!"));
	}

	return isDowloadSuccess;
}

void CMainWnd::setExePath()
{
	TCHAR sExePath[1024] = _T("");
	TCHAR path[1024] = _T("");

	MEMORY_BASIC_INFORMATION mbi;
	static int dummy;
	VirtualQuery(&dummy, &mbi, sizeof(mbi));
	HMODULE h = reinterpret_cast<HMODULE>(mbi.AllocationBase);//得到句柄
	GetModuleFileName(h, sExePath, sizeof(sExePath));//根据句柄得到全路径还有名称，例如 "c:\a\file.exe"
	int y = 0;
	lstrcpy(path, (const TCHAR *)sExePath);
	for (y = (int)_tcslen(sExePath) - 1; y >= 0 && ((const TCHAR)sExePath[y]) != '\\'; y--);
	sExePath[y + 1] = '\0';
	lstrcpy(m_autograderPath, sExePath);
}

//更新逻辑函数：从既定网址下载最新文件到相应的文件
void CMainWnd::downloadLatestFile()
{
	TCHAR sExePath[1024] = _T("");
	TCHAR versionPath[1024];
	TCHAR path[1024] = _T("");

	MEMORY_BASIC_INFORMATION mbi;
	static int dummy;
	VirtualQuery(&dummy, &mbi, sizeof(mbi));
	HMODULE h = reinterpret_cast<HMODULE>(mbi.AllocationBase);//得到句柄
	GetModuleFileName(h, sExePath, sizeof(sExePath));//根据句柄得到全路径还有名称，例如 "c:\a\file.exe"
	int y = 0;
	lstrcpy(path, (const TCHAR *)sExePath);
	for (y = (int)_tcslen(sExePath) - 1; y >= 0 && ((const TCHAR)sExePath[y]) != '\\'; y--);
	sExePath[y + 1] = '\0';
	lstrcpy(m_autograderPath, sExePath);
	_tcscpy(versionPath, sExePath);
	_tcscat(versionPath, _TEXT("version.dat"));

	TCHAR baseUrl[1024] = _T("");
	GetPrivateProfileString(_T("MACRO"), _T("BASEURL"), _T(""), baseUrl, 1024, versionPath);

	int downloadTotalItems = 1;
	int updateLogItems = 1;
	int delItems = 1;

	bool isDownLoadOver = false;
	bool isUpdateLogOver = false;
	bool isDeleteOver = false;
	while (1)
	{
		if (!isDownLoadOver)
		{
			TCHAR downloadFileName[1024] = _T("");
			CString getLineKey;
			getLineKey.Format(_T("%d Get"), downloadTotalItems);
			int ret = GetPrivateProfileString(_T("DOWNLOAD"), getLineKey, _T(""), downloadFileName, 1024, versionPath);

			if (0 == ret || 0 == lstrlen(downloadFileName))
			{
				isDownLoadOver = true;
			}
			else
			{
				++downloadTotalItems;
			}
		}

	    if (!isUpdateLogOver)
		{
			TCHAR updateLog[2048] = _T("");
			CString getLineKey;
			getLineKey.Format(_T("%d LOG"), updateLogItems);
			int ret = GetPrivateProfileString(_T("UPDATELOG"), getLineKey, _T(""), updateLog, 2048, versionPath);
		
			if (0 == ret || 0 == lstrlen(updateLog))
			{
				isUpdateLogOver = true;
			}
			else
			{
				char dest[2048];
				THCAR2char(updateLog, dest);
				updateMsgVec.push_back(dest);
				printf("dest=%s\n", dest);
				++updateLogItems;
			}
	    }

		if (!isDeleteOver) 
		{
			TCHAR delLog[1024] = _T("");
			CString getLineKey;
			getLineKey.Format(_T("%d DELETE"), delItems);
			int ret = GetPrivateProfileString(_T("ACTION"), getLineKey, _T(""), delLog, 1024, versionPath);

			if (0 == ret || 0 == lstrlen(delLog))
			{
				isDeleteOver = true;
			}
			else
			{
				char dest[1024];
				THCAR2char(delLog, dest);
				deleteFilesVec.push_back(dest);
				printf("delte_dest=%s\n", dest);
				++delItems;
			}
		}

		if (isDownLoadOver && isUpdateLogOver && isDeleteOver) break;
	}

	if (deleteFilesVec.size() > 0) 
	{
		m_statusMsg->SetText(_T("正在清理旧文件..."));
		CString pathTemp(m_autograderPath);
		int pos = pathTemp.ReverseFind('\\');
		CString path = pathTemp.Left(pos + 1);

		for (size_t i = 0; i < deleteFilesVec.size(); i++) 
		{
			CString tmp(deleteFilesVec[i].data());
			bool re = DeleteFile(path + tmp);
			
			if (!re) MessageBox(NULL, path + tmp, _T("提示"), NULL);
		}
	}

	int lineNum = 1;
	while (1)
	{
		TCHAR downloadFileName[1024] = _T("");
		CString getLineKey;
		getLineKey.Format(_T("%d Get"), lineNum);

		int ret = GetPrivateProfileString(_T("DOWNLOAD"), getLineKey, _T(""), downloadFileName, 1024, versionPath);
		printf("ret: %d, downloadFileName len: %d\n", ret, lstrlen(downloadFileName));

		if (0 == ret || 0 == lstrlen(downloadFileName))
		{
			m_statusMsg->SetText(_T("更新失败:未找到更新文件信息"));
			return;
		}
		++lineNum;

		int iIndexAt = 0;
		int jIndexAt = 0;
		for (int i = 0; i < lstrlen(downloadFileName); i++)
		{
			if (')' == downloadFileName[i])
			{
				iIndexAt = i;
			}

			if (',' == downloadFileName[i])
			{
				jIndexAt = i;
			}

			if (0 != iIndexAt && 0 != jIndexAt) break;
		}

		if (iIndexAt > jIndexAt)
		{
			m_statusMsg->SetText(_T("更新失败:读取更新文件时发生错误"));
			return;
		}

		TCHAR downloadFileNameSubStr[1024] = _T("");
		lstrcpyn(downloadFileNameSubStr, downloadFileName + iIndexAt + 1, jIndexAt - iIndexAt);

		TCHAR filePath[1024] = _T("");
		TCHAR autoUpgraderExePath[1024] = _T("");
		lstrcpy(autoUpgraderExePath, sExePath);
		lstrcat(autoUpgraderExePath, downloadFileNameSubStr);

		int LastDoubleSlashAt = 0;
		for (int i = lstrlen(autoUpgraderExePath) - 1; i >= 0; i--)
		{
			if ('\\' == autoUpgraderExePath[i])
			{
				LastDoubleSlashAt = i;
				break;
			}
		}

		TCHAR createDir[1024] = _T("");
		lstrcpyn(createDir, autoUpgraderExePath, LastDoubleSlashAt + 1);
		CreateDirectory(createDir, NULL);

		for (int i = 0; i < lstrlen(downloadFileNameSubStr); i++)
		{
			if ('\\' == downloadFileNameSubStr[i])
			{
				downloadFileNameSubStr[i] = '/';
			}
		}

		TCHAR downloadUrl[1024] = _T("");
		TCHAR tBaseSubStr[1024] = _T("");
		lstrcpy(downloadUrl, baseUrl);
		lstrcat(downloadUrl, downloadFileNameSubStr);

		DeleteUrlCacheEntry(downloadUrl); //清理缓存
		HRESULT res = URLDownloadToFile(NULL, downloadUrl, autoUpgraderExePath, 0, NULL);
	
		if (S_OK == res)
		{
			printf("Ok\n");
		}
		else if (E_OUTOFMEMORY == res)
		{
			printf("Buffer length invalid, or insufficient memory\n");
			m_statusMsg->SetText(_T("更新失败：Buffer length invalid, or insufficient memory!"));
			return;
		}
		else if (res == INET_E_DOWNLOAD_FAILURE)
		{
			printf("URL is invalid\n");
			m_statusMsg->SetText(_T("更新失败：URL invalid!"));
			return;
		}
		else
		{
			lstrcat(createDir, _T("\\cache\\"));
			CreateDirectory(createDir, NULL);
			lstrcat(createDir, downloadFileNameSubStr);
			HRESULT re = URLDownloadToFile(NULL, downloadUrl, createDir, 0, NULL);
			if (re != S_OK) 
			{
				::PostMessage(GetHWND(), WM_USER_UPDATE_PROGRESSOR, WPARAM(100), LPARAM(0));
				return;
			}
		}

		//更新进度条，下载完成定义为总进度完成90%	
		int percent = lineNum * 100 / downloadTotalItems;// (lineNum + 1)*0.9 / totalItems;
		if (lineNum == downloadTotalItems) percent = 100;
		::PostMessage(GetHWND(), WM_USER_UPDATE_PROGRESSOR, WPARAM(percent), LPARAM(0));

		CString proNum;
	    proNum.Format(_T("正在更新 : （%d%%）"), percent);
		m_statusMsg->SetText(proNum);
		Sleep(100);
	}
}

void CMainWnd::THCAR2char(const TCHAR* tchStr, char* destChar)
{
	int iLength;

	iLength = WideCharToMultiByte(CP_ACP, 0, tchStr, -1, NULL, 0, NULL, NULL);
	WideCharToMultiByte(CP_ACP, 0, tchStr, -1, destChar, iLength, NULL, NULL);
}

void CMainWnd::setup(void *str)
{
	CMainWnd *fgb = (CMainWnd*)str;
	//fgb->downloadLatestFile();

	if (fgb->testDownloadFile())
	{
		::PostMessage(fgb->GetHWND(), WM_USER_UPDATE_PROGRESSOR, WPARAM(101), LPARAM(0));
	}
	else
	{
		::SendMessage(fgb->GetHWND(), WM_UPDATE_STATUS, 0, 0);
	}
}

bool CMainWnd::SetHideAttribute(TCHAR * lpName ) 
{ 
	DWORD dwResult = ::GetFileAttributes(lpName);
	if (INVALID_FILE_ATTRIBUTES == dwResult)
	{
		return false;
	}
	if (!(FILE_ATTRIBUTE_HIDDEN & dwResult)) // 如果它不是隐藏的 
	{
		if (INVALID_FILE_ATTRIBUTES == ::SetFileAttributes(lpName, dwResult | FILE_ATTRIBUTE_HIDDEN))
		{
			return false;
		}
		return true;
	}
	else// 如果它已经是隐藏的，就当设置成功了 
	{
		return true;
	}
} 

bool CMainWnd::SetNorAttribute( TCHAR * lpName ) 
{ 
	DWORD dwResult = ::GetFileAttributes( lpName ); 
	if( INVALID_FILE_ATTRIBUTES == dwResult ) 
	{ 
	   return false; 
	} 
	if( (FILE_ATTRIBUTE_HIDDEN & dwResult) ) // 如果它是隐藏的 
	{ 
		dwResult &= ~FILE_ATTRIBUTE_HIDDEN;  
		SetFileAttributes(lpName,dwResult);
	   return true; 
	} 
	else// 如果它已经是隐藏的，就当设置成功了 
	{ 
	   return true; 
	} 
} 

std::string CMainWnd::wstringToString(const std::wstring str)
{
	// wstring转string
	unsigned len = str.size() * 4;
	setlocale(LC_CTYPE, "");
	char *p = new char[len];
	wcstombs(p, str.c_str(), len);
	std::string str1(p);
	delete[] p;
	return str1;
}

std::wstring CMainWnd::stringToWstring(const std::string str)
{
	// string转wstring
	unsigned len = str.size() * 2;// 预留字节数
	setlocale(LC_CTYPE, "");     //必须调用此函数
	wchar_t *p = new wchar_t[len];// 申请一段内存存放转换后的字符串
	mbstowcs(p, str.c_str(), len);// 转换
	std::wstring str1(p);
	delete[] p;// 释放申请的内存
	return str1;
}
