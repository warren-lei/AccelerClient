#pragma once
#include <vector>
#include <string>
#include <conio.h>

#define WM_USER_UPDATE_PROGRESSOR 1125
#define WM_UPDATE_STATUS 1126

class CSliderWnd;

class CMainWnd : public WindowImplBase
{
public:
	CMainWnd();
	~CMainWnd();

	LPCTSTR GetWindowClassName() const { return _T("UpgraderMainFrame"); }
	CDuiString GetSkinFile() { return _T("UpgraderMainWnd.xml"); }

	void InitWindow();
	void Notify(TNotifyUI &msg);
	void OnFinalMessage(HWND hWnd);

	bool SetHideAttribute(TCHAR * lpName);
	bool SetNorAttribute(TCHAR * lpName);

	void setExePath();
	void downloadLatestFile();
	static void setup(void *str);

	bool testDownloadFile();

	//进度条更新的消息处理函数
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnUpdateProcessor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	
	LRESULT OnUpdateStatus(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	void THCAR2char(const TCHAR* tchStr, char* destChar);
	string wstringToString(const std::wstring str);
	std::wstring stringToWstring(const std::string str);

private:
	CDuiString m_strInstallPath;
	TCHAR m_strReg[512]; //正则表达式str
	
	CLabelUI* m_statusMsg;
	CProgressUI* m_progressBar;

	std::vector<std::string> updateMsgVec;
	std::vector<std::string> deleteFilesVec;
	TCHAR m_autograderPath[1024];//更新程序所在路径
};