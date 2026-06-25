#pragma once

extern TCHAR userdata[1024];
extern TCHAR sExePath[1024];

#define WM_USER_UPDATE_PROGRESSOR UIMSG_USER+1

struct UninstInfo
{
	int cannotOpenNetPage;//无法打开特定的网页：1是，0否
	int isHighDelay;//是否延迟高
	int isUnstable;//是否不稳定
	int isNotSupportGames;//是否支持加速的游戏
	std::string content;

	UninstInfo()
	{
		cannotOpenNetPage = 0;
		isUnstable = 0;
		isHighDelay = 0;
		isNotSupportGames = 0;
	}
};

class CMainWnd : public WindowImplBase
{
public:
	CMainWnd();
	~CMainWnd();

	CDuiString GetSkinFile() { return _T("UninstallMainWnd.xml"); }
	LPCTSTR GetWindowClassName() const { return _T("Uninstall"); }

	void Notify(TNotifyUI &msg);
	void InitWindow();
	static void DelFloatFile(void *str);

	//进度条更新的消息处理函数
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnUpdateProcessor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

private:
	void DeleteInstalledFile();
	//遍历删除文件及子文件夹
	void TraversalChild(LPCTSTR pszDirPath);
	//卸载程序自删除
	void DelSelf();
	//向服务器提交数据
	void submitUnistInfo(UninstInfo uninstHeader);

	bool KillProcessByName(LPCTSTR strProcessName);
	bool SetNorAttribute(LPCTSTR lpName);
	void removeTapDriver();

	void getSubmitInfo();

	const std::wstring& getCurrentProcessConfig();
	std::string getInstallTime();
	std::string getCurrentTime();
	std::string standardTime(time_t timestamp);
	long long getTimeDifference();

private:
	CTabLayoutUI* m_pTabl;
	CProgressUI* m_progressBar;

private:
	long long m_installTimestamp;
	string m_installTime;
	string m_isAccSuccess;
	wstring m_exePath;
};