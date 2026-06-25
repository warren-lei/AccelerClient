#include "stdafx.h"
#include "MainWnd.h"
#include "SystemInfo.h"
#include "RunCmd.h"

#include  <tlhelp32.h>
#include <algorithm>
#include <io.h>
#include <fstream>
#include <ostream>
#include <WinInet.h>
#include <chrono>
#pragma comment(lib, "wininet.lib")

//rapidjson 解析库
#include "rapidjson/document.h"
#include "rapidjson/prettywriter.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
using namespace rapidjson;

//SEA_Reg_Op m_reg;

int LibcurlPostJson(const std::string & strUrl, const std::string & strPost, std::string & strResponse);
std::string stringToUTF8(const std::string& str);
void tcharToChar(const TCHAR * sourTchar, char * destChar);

using std::string;


CMainWnd::CMainWnd()
{
}

CMainWnd::~CMainWnd()
{
}

void CMainWnd::Notify(TNotifyUI &msg)
{
	if (msg.sType == _T("click"))
	{
		CDuiString name = msg.pSender->GetName();
		if (name == _T("closebtn"))
		{
			Close();
		}
		else if (name == _T("uninstall"))
		{
			KillProcessByName(_T("vsu.exe"));
			m_pTabl->SelectItem(1);
			
			//开始卸载前，将本地配置文件需要上报的数据先读取出来
			getSubmitInfo();
			_beginthread(CMainWnd::DelFloatFile, 0, this);
		}
		else if (name == _T("cancel"))
		{
			Close();
		}
		else if (name == _T("question"))
		{
			ShellExecute(NULL, _T("open"), _T("http://crm2.qq.com/page/portalpage/wpa.php?uin=800088692&aty=0&a=0&curl=&ty=1"), NULL, NULL, SW_SHOWNORMAL);
		}
		else if (name == _T("finish"))
		{
			DuiLib::COptionUI *pOpt0 = static_cast<DuiLib::COptionUI *>(m_pm.FindControl(_T("opt0"))); //安装其他版本 
			DuiLib::COptionUI *pOpt1 = static_cast<DuiLib::COptionUI *>(m_pm.FindControl(_T("opt1"))); //不稳定，加速效果不好 
			DuiLib::COptionUI *pOpt2 = static_cast<DuiLib::COptionUI *>(m_pm.FindControl(_T("opt2"))); //反应慢，加速老失败  
			DuiLib::COptionUI *pOpt3 = static_cast<DuiLib::COptionUI *>(m_pm.FindControl(_T("opt3"))); //不支持我要加速的游戏 
			DuiLib::CEditUI *pOutherEdit = static_cast<DuiLib::CEditUI *>(m_pm.FindControl(_T("otherEdit"))); //其他原因

			//卸载信息
			UninstInfo uninstHeader;

			if (pOpt0->IsSelected())
			{
				uninstHeader.cannotOpenNetPage = 1;  //无法打开特定的网页 
			}
			if (pOpt1->IsSelected())
			{
				uninstHeader.isHighDelay = 1; //反应慢，加速老失败
			}
			if (pOpt2->IsSelected())
			{
				uninstHeader.isUnstable = 1; //不稳定，加速效果不好
			}
			if (pOpt3->IsSelected())
			{
				uninstHeader.isNotSupportGames = 1;   //不支持我要加速的游戏				
			}

			if (pOutherEdit->GetText().GetLength() < 1024)
			{
				char content[1024] = "";
				tcharToChar(pOutherEdit->GetText(), content);
				uninstHeader.content = content;
			}

			//调用成员函数向服务器提交数据
			submitUnistInfo(uninstHeader);

			Close();
		}
	}
	else if (msg.sType == _T("killfocus"))
	{
		if (msg.pSender->GetName() == _T("otherEdit"))
		{
			//获得其他原因Label的指针
			DuiLib::CLabelUI *pOtherLebel = static_cast<DuiLib::CLabelUI *>(m_pm.FindControl(_T("otherLabel")));
			//otherEdit text不为空
			if (((DuiLib::CEditUI *)msg.pSender)->GetText() != _T(""))
			{
				if (pOtherLebel) //指针不为空
					pOtherLebel->SetTextColor(0XFF101010);
			}
			else
			{
				if (pOtherLebel)
					pOtherLebel->SetTextColor(0XFFBBBBBB);
			}
		}
	}
}

void CMainWnd::InitWindow()
{
	m_pTabl = static_cast<CTabLayoutUI *>(m_pm.FindControl(_T("progress_tab")));
	m_progressBar = static_cast<CProgressUI *>(m_pm.FindControl(_T("progress")));
}

LRESULT CMainWnd::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return WindowImplBase::HandleMessage(uMsg, wParam, lParam);
}

LRESULT CMainWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;
	switch (uMsg)
	{
	case WM_USER_UPDATE_PROGRESSOR: 
		lRes = OnUpdateProcessor(uMsg, wParam, lParam, bHandled); 
		break;
	default: break;
	}

	return lRes;
}

LRESULT CMainWnd::OnUpdateProcessor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if (wParam > 99)
	{
		m_progressBar->SetValue(100);
		m_pTabl->SelectItem(2);
	}
	else
	{
		m_progressBar->SetValue((int)wParam);
	}
	return 0;
}

void CMainWnd::removeTapDriver()
{
	bool ret = false;
	std::string _dllPath = WstringToString(GetCurrentProcessRootDir().c_str());
	std::string devcon;

	if (IsWow64())
	{
		//devcon = std::string("\"") + _dllPath+".\\driver\\driver_x64\\devcon.exe"+std::string("\"");
		devcon = std::string("\"") + _dllPath + ".\\data\\tap-win64\\tapinstall.exe" + std::string("\"");

	}
	else
	{
		//devcon = std::string("\"") + _dllPath + ".\\driver\\driver_x86\\devcon.exe" + std::string("\"");
		devcon = std::string("\"") + _dllPath + ".\\data\\tap-win32\\tapinstall.exe" + std::string("\"");
	}
	std::string runcmd = devcon + " remove tap0901";
	std::string retstr = CallCmd(runcmd);
	const size_t spcidx = retstr.find("device(s) were removed");
	if (spcidx != std::string::npos)
	{
		ret = true;
	}
	else
	{
		ret = false;
	}
}

void CMainWnd::getSubmitInfo()
{
	//获取安装时间
	m_installTime = getInstallTime();
	
	//是否加速成功过，""->没有加速过，0->没有加速成功过，1->加速成功过
	TCHAR accState[100] = L"";
	GetPrivateProfileString(L"acc_state", L"acc_success", L"", accState, 100, getCurrentProcessConfig().c_str());
	if (lstrcmp(accState, L"") == 0)
	{
		m_isAccSuccess = "";
	}
	else if (lstrcmp(accState, L"0") == 0)
	{
		m_isAccSuccess = "0";
	}
	else
	{
		m_isAccSuccess = "1";
	}
}

void CMainWnd::DelFloatFile(void *str)
{
	CMainWnd * fgb = (CMainWnd*)str;

	fgb->removeTapDriver();

	//删除桌面快捷方式
	TCHAR deskpath[MAX_PATH];
	SHGetSpecialFolderPath(0, deskpath, CSIDL_DESKTOPDIRECTORY, 0);
	_tcscat(deskpath, _T("\\V速智能加速器.lnk"));
	_tremove(deskpath);

	//删除开始菜单
	TCHAR startmenupath[MAX_PATH];
	memset(startmenupath, 0, MAX_PATH);
	HKEY hKey;
	DWORD dwType;
	DWORD dwSize;
	long result = RegOpenKeyEx(HKEY_CURRENT_USER, _T("Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders"),
		NULL, KEY_QUERY_VALUE, &hKey);
	if (result == ERROR_SUCCESS)
	{
		dwSize = 512;
		// 查询Programs的键值并把查询到的结果保存在字符串“chDir”中（因为Windows 并不一定安装在c盘中，所以要查询注册表） 
		result = RegQueryValueEx(hKey, _T("Programs"), 0, &dwType, (LPBYTE)startmenupath, &dwSize);
		result = RegCloseKey(hKey);
	}
	_tcscat(startmenupath, _T("\\vsu\\"));
	TCHAR unpath[MAX_PATH];
	_tcscpy(unpath, startmenupath);
	_tcscat(unpath, _T("卸载.lnk"));
	_tremove(unpath);
	memset(unpath, 0, sizeof(unpath));
	_tcscpy(unpath, startmenupath);
	_tcscat(unpath, _T("V速智能加速器.lnk"));
	_tremove(unpath);
	_tremove(startmenupath);

	//更新进度条,93%
	::PostMessage(fgb->GetHWND(), WM_USER_UPDATE_PROGRESSOR, WPARAM(43), LPARAM(0));
	Sleep(500); //没啥意义，就是展示下进度条

	fgb->DeleteInstalledFile();
	SetWindowPos(fgb->m_hWnd, HWND_TOP, 0, 0, 550, 550, SWP_NOMOVE);
}


void CMainWnd::DeleteInstalledFile()
{
	TCHAR sExePath[MAX_PATH] = _T("");
	TCHAR s_keychild[MAX_PATH] = _T("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\vaiee");
	TCHAR s_keydel[MAX_PATH] = _T("vaiee");

	m_reg.ReadValue(HKEY_LOCAL_MACHINE, s_keychild, _T("UninstallString"), sExePath, _T(""), TRUE);
	
	//uninstall old version
	if (lstrlen(sExePath) == 0)
	{
		lstrcpy(s_keychild, _T("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\vaiee"));
		lstrcpy(s_keydel, _T("vaiee"));
		m_reg.ReadValue(HKEY_LOCAL_MACHINE, s_keychild, _T("UninstallString"), sExePath, _T(""), TRUE);
	}


	int y = 0;
	int i = _tcslen(sExePath);

	for (y = (int)_tcslen(sExePath) - 1; y >= 0 && sExePath[y] != '\\'; y--);
	sExePath[y + 1] = '\0';

	TCHAR strpath[200] = _T("");
	_tcscpy(strpath, sExePath);
	_tcscat(strpath, _T("TaskSkin"));
	SetNorAttribute(strpath);
	TCHAR pathsss[100] = _T("");
	_tcsncpy(pathsss, sExePath, _tcslen(sExePath));

	vector<TCHAR*> delvalue;
	delvalue.push_back(_T("DisplayName"));
	delvalue.push_back(_T("URLInfoAbout"));
	delvalue.push_back(_T("Publisher"));
	delvalue.push_back(_T("DisplayIcon"));
	delvalue.push_back(_T("setlnk"));
	delvalue.push_back(_T("DisplayVersion"));
	delvalue.push_back(_T("UninstallString"));
	delvalue.push_back(_T("QY4"));
	m_reg.RemoveRegValue(HKEY_LOCAL_MACHINE, s_keychild, delvalue);
	m_reg.RemoveRegKey(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall"), s_keydel);

	//更新进度条,96%
	::PostMessage(m_hWnd, WM_USER_UPDATE_PROGRESSOR, WPARAM(93), LPARAM(0));

	if (_tcslen(pathsss) >0)
	{
		TraversalChild(pathsss);
	}

	//更新进度条,96%
	::PostMessage(m_hWnd, WM_USER_UPDATE_PROGRESSOR, WPARAM(96), LPARAM(0));

	DelSelf();
}

void CMainWnd::TraversalChild(LPCTSTR pszDirPath)
{
	CDuiString strFindPath = pszDirPath;
	strFindPath += _T("\\*.*");

	long lFile;
	CDuiString strChildPath;
	_tfinddata_t files;
	lFile = _tfindfirst(strFindPath.GetData(), &files);
	if (lFile == -1)
	{
		return;
	}
	while (_tfindnext(lFile, &files) == 0)
	{
		if (files.attrib == _A_SUBDIR)
		{
			if ((_tcscmp(files.name, _T(".")) == 0) || (_tcscmp(files.name, _T("..")) == 0))
			{
				continue;
			}
			strChildPath = pszDirPath;
			strChildPath += _T("\\");
			strChildPath += files.name;

			TraversalChild(strChildPath.GetData());
		}
		else
		{
			CDuiString strDelFile(pszDirPath);
			strDelFile += _T("\\");
			strDelFile += files.name;
			_tremove(strDelFile);
		}
	}

	_findclose(lFile);

	_trmdir(pszDirPath);
}

void CMainWnd::DelSelf()
{
	char templ[] =
		":Repeat\r\ndel \"%s\"\r\n"
		"if exist \"%s\" goto Repeat\r\n"
		"del \"%s\\DuiLib.dll\"\r\n"
		"del \"%s\\libcurl.dll\"\r\n"
		"rmdir /q \"%s\"\r\ndel \"%s\"\r\nexit";

	char temppath[MAX_PATH];
	char modulename[MAX_PATH];
	char folder[MAX_PATH];


	GetTempPathA(MAX_PATH, temppath);
	strcat(temppath, "uninstallself.bat");

	GetModuleFileNameA(NULL, modulename, MAX_PATH);
	strcpy(folder, modulename);

	char *pb = strrchr(folder, '\\');
	if (pb != NULL)
		*pb = 0;

	HANDLE hf;
	hf = CreateFileA(temppath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hf != INVALID_HANDLE_VALUE)
	{
		DWORD len;
		char bat[4096];
		sprintf(bat, templ, modulename, modulename, folder, folder, folder, temppath);

		WriteFile(hf, bat, strlen(bat), &len, NULL);
		CloseHandle(hf);
		ShellExecuteA(NULL, "open", temppath, NULL, NULL, SW_HIDE);
	}

	//更新进度条,100%
	::PostMessage(m_hWnd, WM_USER_UPDATE_PROGRESSOR, WPARAM(100), LPARAM(0));
}


int UnicodeToUtf8(TCHAR* szUnicode, char* dest, int dstLen)
{
	int ansiLen = ::WideCharToMultiByte(CP_UTF8, NULL, szUnicode, wcslen(szUnicode), NULL, 0, NULL, NULL);
	//同上，分配空间要给'\0'留个空间 

	if (ansiLen + 1 >dstLen)
	{
		//return -2;
		return -(ansiLen + 1);
	}
	//char* szAnsi = new char[ansiLen + 1]; 
	//转换 
	//unicode版对应的strlen是wcslen 
	::WideCharToMultiByte(CP_UTF8, NULL, szUnicode, wcslen(szUnicode), dest, ansiLen, NULL, NULL);
	//最后加上'\0' 
	dest[ansiLen] = '\0';
	//Ansi版的MessageBox API 
	//printf("c:%s\n",szAnsi);
	return ansiLen;
	//写文本同ansi to unicode 
}


void CMainWnd::submitUnistInfo(UninstInfo uninstHeader)
{
	try
	{
		char clientVersion[] = "1.1.6";
		char channel[] = "official";

		SystemInfo sysInfoHeader;
		char macData[100] = "";
		sysInfoHeader.getMac(macData);

		//生成Json串
		rapidjson::Document jsonDoc;//生成一个dom元素Document
		rapidjson::Document::AllocatorType &allocator = jsonDoc.GetAllocator(); //获取分配器
		rapidjson::Value uninstallReason(rapidjson::kArrayType);//创建一个Object类型的元素
		jsonDoc.SetObject();

		if (uninstHeader.cannotOpenNetPage == 1)
		{
			uninstallReason.PushBack("无法打开特定的网页", allocator);
		}

		if (uninstHeader.isHighDelay == 1)
		{
			uninstallReason.PushBack("延迟高，加速效果不好", allocator);
		}

		if (uninstHeader.isUnstable == 1)
		{
			uninstallReason.PushBack("不稳定，加速经常失败", allocator);
		}

		if (uninstHeader.isNotSupportGames == 1)
		{
			uninstallReason.PushBack("无法加速我想玩的游戏", allocator);
		}

		if (uninstHeader.content.size() != 0)
		{
			rapidjson::Value contentStr;
			contentStr.SetString(uninstHeader.content.c_str(), uninstHeader.content.size());
			uninstallReason.PushBack(contentStr, allocator);
		}

		jsonDoc.AddMember("reason", uninstallReason, allocator);
		jsonDoc.AddMember("uninstall_time", rapidjson::StringRef(getCurrentTime().c_str(), getCurrentTime().size()), allocator);
		jsonDoc.AddMember("install_time", rapidjson::StringRef(m_installTime.c_str(), m_installTime.size()), allocator);
		jsonDoc.AddMember("time_difference", getTimeDifference(),  allocator);
		jsonDoc.AddMember("channel", rapidjson::StringRef(channel, strlen(channel)), allocator);
		jsonDoc.AddMember("version", rapidjson::StringRef(clientVersion, strlen(clientVersion)), allocator);
		jsonDoc.AddMember("mac", rapidjson::StringRef(macData, strlen(macData)), allocator);
		
		jsonDoc.AddMember("acc_state", rapidjson::StringRef(m_isAccSuccess.c_str(), m_isAccSuccess.size()), allocator);

		//将json串生成字符串
		rapidjson::StringBuffer buffer;
		rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
		jsonDoc.Accept(writer);
		std::string strJson = buffer.GetString();

		std::string reponseData;
		std::string utfData;
		utfData = stringToUTF8(strJson);

		int ret = LibcurlPostJson("https://shadow.vaiee.com/report/uninstall.do", utfData, reponseData);
	}
	catch (const std::exception&)
	{

	}
}

long long CMainWnd::getTimeDifference()
{
	std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp;
	tp = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now());
	auto tmp = std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch());

	long long tDiff = tmp.count() - m_installTimestamp;
	return tDiff;
}

std::string CMainWnd::getCurrentTime()
{
	std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp;
	tp = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now());
	auto tmp = std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch());
	
	return standardTime(tmp.count());
}

std::string CMainWnd::getInstallTime()
{
	TCHAR installTime[1024] = L"";
	GetPrivateProfileString(L"install_time", L"timestamp", L"", installTime, 1024, getCurrentProcessConfig().c_str());

	if (lstrcmp(installTime, L"") == 0)
	{
		m_installTimestamp = 0;
		return "1970-01-01 08:00:00";
	}
	else
	{
		m_installTimestamp = _wtoi(installTime);
		return standardTime(_wtoi(installTime));
	}
}

std::string CMainWnd::standardTime(time_t timestamp)
{
	char now[64];

	struct tm *ttime;
	ttime = localtime(&timestamp);
	strftime(now, 64, "%Y-%m-%d %H:%M:%S", ttime);
	return now;
}

const std::wstring& CMainWnd::getCurrentProcessConfig()
{
	static std::wstring user_config_path;
	if (user_config_path.empty())
	{
		TCHAR exe_path[MAX_PATH] = { 0 };
		::GetModuleFileName(NULL, exe_path, sizeof(exe_path));
		user_config_path = exe_path;
		user_config_path = user_config_path.substr(0, user_config_path.rfind(L"\\"));
		m_exePath = user_config_path;
		user_config_path += L"\\config.ini";
	}
	return user_config_path;
}

bool CMainWnd::KillProcessByName(LPCTSTR strProcessName)
{
	if (NULL == strProcessName)
	{
		return false;
	}
	HANDLE handle32Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (INVALID_HANDLE_VALUE == handle32Snapshot)
	{
		return false;
	}
	PROCESSENTRY32 pEntry;
	pEntry.dwSize = sizeof(PROCESSENTRY32);

	if (Process32First(handle32Snapshot, &pEntry))
	{
		bool bFound = false;
		if (!_tcsicmp(pEntry.szExeFile, strProcessName))
		{
			bFound = true;
		}
		while ((!bFound) && Process32Next(handle32Snapshot, &pEntry))
		{
			if (!_tcsicmp(pEntry.szExeFile, strProcessName))
			{
				bFound = true;
			}
		}
		if (bFound)
		{
			CloseHandle(handle32Snapshot);
			HANDLE handle = OpenProcess(PROCESS_TERMINATE, FALSE, pEntry.th32ProcessID);
			BOOL bResult = TerminateProcess(handle, 0);
			return bResult;
		}
	}

	CloseHandle(handle32Snapshot);
	return false;
}

bool CMainWnd::SetNorAttribute(LPCTSTR lpName)
{
	DWORD dwResult = ::GetFileAttributes(lpName);
	if (INVALID_FILE_ATTRIBUTES == dwResult)
	{
		return false;
	}
	if (FILE_ATTRIBUTE_HIDDEN & dwResult)
	{
		dwResult &= ~FILE_ATTRIBUTE_HIDDEN;
		SetFileAttributes(lpName, dwResult);
		return true;
	}
	else
	{
		return true;
	}
}

static size_t OnWirteData(void* buffer, size_t size, size_t nmemb, void* lpVoid)
{
	std::string* str = dynamic_cast<std::string*>((std::string *) lpVoid);
	if (NULL == str || NULL == buffer)
	{
		return -1;
	}

	char* pData = (char*)buffer;
	str->append(pData, size* nmemb);
	return nmemb;
}

int LibcurlPostJson(const std::string & strUrl, const std::string & strPost, std::string & strResponse)
{
	strResponse = "";
	bool m_bDebug = false;
	CURLcode res;
	CURL* curl = curl_easy_init();
	if (NULL == curl)
	{
		return CURLE_FAILED_INIT;
	}

	curl_easy_setopt(curl, CURLOPT_URL, strUrl.c_str());
	struct curl_slist *headers = NULL;

	//增加HTTP header
	headers = curl_slist_append(headers, "Content-Type:application/json;charset=UTF-8");

	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, false);//设定为不验证证书和HOST
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, false);

	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);// 改协议头
	curl_easy_setopt(curl, CURLOPT_POST, 1);
	curl_easy_setopt(curl, CURLOPT_POSTFIELDS, strPost.c_str());
	curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, OnWirteData);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&strResponse);
	curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1);
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 3);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 20);

	res = curl_easy_perform(curl);

	if (res != CURLE_OK)
	{
		char errdata[1024] = "";
		sprintf_s(errdata, "curl_easy_perform() failed:%s\n", curl_easy_strerror(res));
		strResponse = errdata;
	}
	else
	{
		long responseCode = 0;
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);
		res = (CURLcode)responseCode;
	}

	curl_easy_cleanup(curl);

	return res;
}

std::string stringToUTF8(const std::string& str)
{
	int nwLen = ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);

	wchar_t * pwBuf = new wchar_t[nwLen + 1];//一定要加1，不然会出现尾巴  
	ZeroMemory(pwBuf, nwLen * 2 + 2);

	::MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.length(), pwBuf, nwLen);

	int nLen = ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, -1, NULL, NULL, NULL, NULL);

	char * pBuf = new char[nLen + 1];
	ZeroMemory(pBuf, nLen + 1);

	::WideCharToMultiByte(CP_UTF8, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);

	std::string retStr(pBuf);

	delete[]pwBuf;
	delete[]pBuf;

	pwBuf = NULL;
	pBuf = NULL;

	return retStr;
}

void tcharToChar(const TCHAR * sourTchar, char * destChar)
{
	int iLength;
	//获取字节长度   
	iLength = WideCharToMultiByte(CP_ACP, 0, sourTchar, -1, NULL, 0, NULL, NULL);
	//将tchar值赋给_char    
	WideCharToMultiByte(CP_ACP, 0, sourTchar, -1, destChar, iLength, NULL, NULL);
}

