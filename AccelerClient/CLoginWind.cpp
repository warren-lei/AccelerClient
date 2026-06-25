#include "stdafx.h"
#include "CLoginWind.h"
#include "MyMessageBox.h"
#include "GlobalData.h"
#include "util.h"
#include "Encrypt.h"
#include "base/bind.h"
#include "base/file_path.h"
#include "base/stringprintf.h"
#include "base/string_split.h"
#include "base/sys_string_conversions.h"
#include "Threads/ThreadsManager.h"
#include "ProfileWapper.h"
#include "SystemInfo.h"
#include "Base64UrlSafe.h"
#include "sqlite/SqliteManager.h"

#include <regex>

CLoginWnd::CLoginWnd() 
	: m_comboboxFocus(false)
	, m_currentRegisterSendTime(g_sendMessageTime)
	, m_currentLoginSendTime(g_sendMessageTime)
	, m_currentResetPasswordTime(g_sendMessageTime)
	, m_isAllowPhoneLogin(true)
{
	ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CLoginWnd::setCommonInformation, base::Unretained(this)));
}

CLoginWnd::~CLoginWnd()
{
}

void CLoginWnd::InitWindow()
{
	m_versionLabel = static_cast<CLabelUI*>(m_pm.FindControl(_T("version_label")));
	m_switchPage = static_cast<CTabLayoutUI*>(m_pm.FindControl(_T("login_register_swich")));
	m_switchLoginPage = static_cast<CTabLayoutUI*>(m_pm.FindControl(_T("swich_login_page")));
	m_minBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"login_wnd_min"));
	m_closeBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"login_wnd_close"));

	// 底部账号密码选项页面控件 
	m_bottomPage = static_cast<CVerticalLayoutUI*>(m_pm.FindControl(L"bottom_page"));
	m_bottomPageBtn = static_cast<COptionUI*>(m_pm.FindControl(L"spread_hidden_page_button"));
	m_autoLoginOpt = static_cast<COptionUI*>(m_pm.FindControl(L"auto_login"));
	m_rememberPasswdOpt = static_cast<COptionUI*>(m_pm.FindControl(L"remember_passwd"));
	m_openRegisterPageBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"register_account_btn"));
	m_forgottonPasswdBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"find_passwd_btn"));
	// 账号密码登录页面控件 
	m_userNameEdit = static_cast<CEditUI*>(m_pm.FindControl(L"account_edit"));
	m_passwdEdit = static_cast<CEditUI*>(m_pm.FindControl(L"passwd_edit"));
	m_loginTipsLabel = static_cast<CLabelUI*>(m_pm.FindControl(L"login_tips"));
	m_loginIconLabel = static_cast<CLabelUI*>(m_pm.FindControl(L"tips_icon"));
	//m_accountCombobox = static_cast<CComboBoxUI*>(m_pm.FindControl(L"account_combo"));
	m_loginBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"login_btn"));
	m_switchToPhoneLoginPageBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"swicht_login_btn"));	
	// 手机验证码登录页面控件 resend_captcha_btn
    m_phoneLoginBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"phone_login_btn"));
	m_sendMsgBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"send_captcha_btn"));
	m_resendMsgBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"resend_captcha_btn"));
	m_switchToAccountLoginPageBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"switch_account_login_btn"));
	m_phoneNumberEdit = static_cast<CEditUI*>(m_pm.FindControl(L"phone_edit"));
	m_captchaEdit = static_cast<CEditUI*>(m_pm.FindControl(L"message_code_edit"));
	m_phoneTipsLabel = static_cast<CLabelUI*>(m_pm.FindControl(L"phone_login_tips"));
	// 注册页面控件
	m_registerAccountEdit = static_cast<CEditUI*>(m_pm.FindControl(L"register_phone_edit"));
	m_registerPasswordEdit = static_cast<CEditUI*>(m_pm.FindControl(L"register_passwd_edit"));
	m_registerRepeatPasswordEdit = static_cast<CEditUI*>(m_pm.FindControl(L"register_repeat_passwd_edit"));
	m_registerCaptchaEdit = static_cast<CEditUI*>(m_pm.FindControl(L"register_captcha_edit"));
	m_registerTipsLabel = static_cast<CLabelUI*>(m_pm.FindControl(L"register_phone_login_tips"));
	m_registerBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"register__btn"));
	m_registerSendMsgBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"register_send_captcha_btn"));
	m_registerDisableBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"send_captcha_disable_btn"));
	m_switchToLoginPageBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"switch_login_btn"));

	//重置密码控件
    m_resetNextBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"reset_phone_login_btn"));
	m_resetSendMsgBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"reset_send_captcha_btn"));
	m_resetResendMsgBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"reset_resend_captcha_btn"));
	m_resetSwitchToLoginPageBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"reset_switch_to_login_btn"));
	m_resetPhoneNumberEdit = static_cast<CEditUI*>(m_pm.FindControl(L"reset_phone_edit"));
	m_resetCaptchaEdit = static_cast<CEditUI*>(m_pm.FindControl(L"reset_message_code_edit"));
	m_resetPhoneTipsLabel = static_cast<CLabelUI*>(m_pm.FindControl(L"reset_phone_login_tips"));

	m_resetConfirmBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"reset_passwd_confirm_btn"));
	m_returnToLoginPageBtn = static_cast<CButtonUI*>(m_pm.FindControl(L"reset_return_login_btn"));
	m_inputNewPasswdEdit = static_cast<CEditUI*>(m_pm.FindControl(L"reset_passwd_edit"));
	m_confirmPasswdEdit = static_cast<CEditUI*>(m_pm.FindControl(L"preset_passwd_again_edit"));
	m_resetPasswdTipsLabel = static_cast<CLabelUI*>(m_pm.FindControl(L"reset_password_tips"));

	m_versionLabel->SetText(g_wVersionName.c_str());
	//m_loginTipsLabel->SetText(L"");
	initControlStateFromIniFile();
	initMainWindow();

	resetFocus(false);
	initBottomPage();
	switchPage(L"login_page", LOGIN_REGISTER_SWITCH);

	//开启更新检测
	ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
		base::Bind(&CLoginWnd::startCheckVersionUpdates, base::Unretained(this)));

	// 如果自动登录选中的话，那么异步登录
	if (m_autoLoginOpt->IsSelected())
	{
		setLoginButtonState(true);
		ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
			base::Bind(&CLoginWnd::beginLogin, base::Unretained(this)));
	}
}

void CLoginWnd::Notify(TNotifyUI& msg)
{
	if (msg.sType == _T("windowinit"))
	{
		//initMainWindow();
	}
	else if (msg.sType == _T("click"))
	{
		if (msg.pSender == m_loginBtn)
		{
			setLoginButtonState(true);
			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
				base::Bind(&CLoginWnd::beginLogin, base::Unretained(this)));
		}
		else if (msg.pSender == m_registerBtn)
		{
			registerUserAccount();
		}
		else if (msg.pSender == m_forgottonPasswdBtn)
		{
			//ShellExecute(NULL, _T("open"), _T("http://www.baidu.com"), NULL, NULL, SW_SHOWNORMAL);
			m_resetPhoneTipsLabel->SetText(L"请输入您的手机号码");
			m_resetPasswdTipsLabel->SetText(L"请输入您的新密码");
			switchPage(L"reset_password_page", ACCOUNT_CAPTCHA_SWITCH);
		}
		else if (msg.pSender == m_resetNextBtn)
		{
			if (m_resetCaptchaEdit->GetText().GetLength() != 6)
			{
				m_resetPhoneTipsLabel->SetText(L"您输入的验证码位数有误");
				return;
			}
			switchPage(L"reset_password_last_page", ACCOUNT_CAPTCHA_SWITCH);
		}
		else if (msg.pSender == m_resetConfirmBtn)
		{
			resetPasswordOperation();
		}
		else if (msg.pSender == m_minBtn)
		{
			SendMessage(WM_SYSCOMMAND, SC_MINIMIZE, 0);
		}
		else if (msg.pSender == m_closeBtn)
		{
			Close(0);
		}
		else if (msg.pSender == m_autoLoginOpt)
		{
			if (!m_autoLoginOpt->IsSelected())
			{
				m_rememberPasswdOpt->Selected(true);
			}
		}
		else if (msg.pSender == m_rememberPasswdOpt)
		{
			if (m_rememberPasswdOpt->IsSelected())
			{
				m_autoLoginOpt->Selected(false);
			}
		}
		else if (msg.pSender == m_switchToPhoneLoginPageBtn)
		{
			switchPage(L"phone_login_page", ACCOUNT_CAPTCHA_SWITCH);
		}
		else if (msg.pSender == m_switchToAccountLoginPageBtn || msg.pSender == m_resetSwitchToLoginPageBtn
			|| msg.pSender == m_returnToLoginPageBtn)
		{
			switchPage(L"account_password_page", ACCOUNT_CAPTCHA_SWITCH);
		}
		else if (msg.pSender == m_openRegisterPageBtn)
		{
			switchPage(L"register_page", LOGIN_REGISTER_SWITCH);
		}
		else if (msg.pSender == m_switchToLoginPageBtn)
		{
			switchPage(L"login_page", LOGIN_REGISTER_SWITCH);
		}
		else if (msg.pSender == m_sendMsgBtn || msg.pSender == m_registerSendMsgBtn
			|| msg.pSender == m_resetSendMsgBtn)
		{
			sendMessageCaptcha();
		}
		else if (msg.pSender == m_phoneLoginBtn)
		{
			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
				base::Bind(&CLoginWnd::beginCaptchaLogin, base::Unretained(this)));		
		}
		else if (msg.pSender == m_bottomPageBtn)
		{
			setBottomPageStatus();
		}
	}
	else if (msg.sType == _T("itemselect"))
	{
		OnSelectedChanged(msg);
	}
	else if (msg.sType == _T("textchanged"))
	{
		OnTextChanged(msg);
	}
	else if (msg.sType == _T("setfocus"))
	{
		OnSetFocus(msg);
	}
	else if (msg.sType == _T("killfocus"))
	{
		OnKillFocus(msg);
	}

	WindowImplBase::Notify(msg);
}

DuiLib::CDuiString CLoginWnd::GetSkinFile()
{
	return _T("LoginWnd.xml");
}

LPCTSTR CLoginWnd::GetWindowClassName(void) const
{
	return _T("LoginWnd");
}

LRESULT CLoginWnd::MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, bool& bHandled)
{
	if (uMsg == WM_KEYDOWN && wParam == VK_RETURN)
	{
		if (m_currentPageName == L"account_password_page")
		{
			setLoginButtonState(true);
			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
				base::Bind(&CLoginWnd::beginLogin, base::Unretained(this)));
		}
		else if (m_currentPageName == L"phone_login_page")
		{
			ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
				base::Bind(&CLoginWnd::beginCaptchaLogin, base::Unretained(this)));
		}
		else if (m_currentPageName == L"register_page")
		{
			registerUserAccount();
		}

		bHandled = true;
	}

	return FALSE;
}

LRESULT CLoginWnd::OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	WindowImplBase::OnDestroy(uMsg, wParam, lParam, bHandled);
	bHandled = FALSE;
	PostQuitMessage(0L);
	return 0;
}

LRESULT CLoginWnd::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret = WindowImplBase::HandleMessage(uMsg, wParam, lParam);
	return ret;
}

LRESULT CLoginWnd::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	LRESULT lRes = 0;
	switch (uMsg)
	{
	case WM_CREATE:        
		//lRes = OnCreate(uMsg, wParam, lParam, bHandled);
		break;
	case WM_CHECK_USER_ACCOUNT:
		OnCheckUserAccount(lParam);
		break;
	case WM_TIMER:
		lRes = OnTimer(uMsg, wParam, lParam, bHandled);
		break;
	case WM_SET_LOGIN_BUTTON_STATE:
		setLoginButtonState(lParam);
		break;
	case WM_BEGIN_CAPTCHA_LOGIN:
		checkPhoneLoginData();
		break;
	case WM_AFTER_CAPTCHA_LOGIN:
		setPhoneLoginAferInfo();
		break;
	case WM_SET_MAIN_WINDOW_INFO:
		setMainWindowInfo();
		break;
	default:
		bHandled = FALSE;
	}
	return WindowImplBase::HandleCustomMessage(uMsg, wParam, lParam, bHandled);
}

LRESULT CLoginWnd::OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL & bHandled)
{
	if (TIMER_ID_REGISTER_PROGRESS == wParam)
	{
		m_registerSendMsgBtn->SetVisible(false);
		m_registerDisableBtn->SetVisible(true);
		m_currentRegisterSendTime--;
		TCHAR resendTime[1024] = _T("");
		wsprintf(resendTime, _T("重新发送(%d%s)"), m_currentRegisterSendTime, _T("s"));
		m_registerDisableBtn->SetText(resendTime);

		if (m_currentRegisterSendTime < 1)
		{
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_REGISTER_PROGRESS);
			m_currentRegisterSendTime = g_sendMessageTime;
			m_registerSendMsgBtn->SetVisible(true);
			m_registerDisableBtn->SetVisible(false);
			m_registerDisableBtn->SetText(_T(""));
		}
	}
	else if (TIMER_ID_LOGIN_PROGRESS == wParam)
	{
		m_resendMsgBtn->SetVisible(true);
		m_currentLoginSendTime--;
		TCHAR resendTime[1024] = _T("");
		wsprintf(resendTime, _T("重新发送(%d%s)"), m_currentLoginSendTime, _T("s"));
		m_resendMsgBtn->SetText(resendTime);

		if (m_currentLoginSendTime < 1)
		{
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_LOGIN_PROGRESS);
			m_currentLoginSendTime = g_sendMessageTime;
			m_sendMsgBtn->SetVisible(true);
			m_resendMsgBtn->SetVisible(false);
			m_resendMsgBtn->SetText(_T(""));
		}
	}
	else if (TIMER_ID_RESET_PASSWORD_PROGRESS == wParam)
	{
		m_resetResendMsgBtn->SetVisible(true);
		m_currentResetPasswordTime--;
		TCHAR resendTime[1024] = _T("");
		wsprintf(resendTime, _T("重新发送(%d%s)"), m_currentResetPasswordTime, _T("s"));
		m_resetResendMsgBtn->SetText(resendTime);

		if (m_currentResetPasswordTime < 1)
		{
			KillTimer(m_pm.GetPaintWindow(), TIMER_ID_RESET_PASSWORD_PROGRESS);
			m_currentResetPasswordTime = g_sendMessageTime;
			m_resetSendMsgBtn->SetVisible(true);
			m_resetResendMsgBtn->SetVisible(false);
			m_resetResendMsgBtn->SetText(_T(""));
		}
	}
	return 0;
}

void CLoginWnd::initMainWindow()
{
	m_mainWindow.reset(new CMainWnd(this));

	m_parentHWND.reset(new ParentHWND());
	m_parentHWND->Create(NULL, g_wVersionName.c_str(), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);  //WS_EX_PALETTEWINDOW
	m_parentHWND->CenterWindow();
	m_parentHWND->ShowWindow(false);

	m_sliderWindow.reset(new CSliderWnd(m_mainWindow.get()));
	m_sliderWindow->Create(m_parentHWND->GetHWND(), g_wVersionName.c_str(), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);  //WS_EX_PALETTEWINDOW
	m_sliderWindow->CenterWindow();
	m_sliderWindow->ShowWindow(false);

	m_mainWindow->Create(m_sliderWindow->GetHWND(), g_wVersionName.c_str(), UI_WNDSTYLE_DIALOG, WS_EX_WINDOWEDGE);  //WS_EX_PALETTEWINDOW
	m_mainWindow->CenterWindow();
	m_mainWindow->ShowWindow(false);
	m_mainWindow->setSliderWnd(m_sliderWindow.get());
	m_mainWindow->setParentHWND(m_parentHWND.get());
}

void CLoginWnd::initControlStateFromIniFile()
{
	m_iniFilePath = util::GetUserConfigPath();

	// 读accountlist
	std::wstring userDataKey = L"user_data";
	std::wstring m_accountListkey = L"user_data";
	std::wstring accountList;
	//GetPrivateProfileString(userDataKey.c_str(), m_accountListkey.c_str(), L"", accountList, 1024, m_iniFilePath.c_str());
	
	accountList = ReadProFile(userDataKey.c_str(), m_accountListkey.c_str(), L"", 1024, m_iniFilePath.c_str(), false);
	
	//std::wstring accountListDecrypted = encrypt::DecryptData(accountList);
	std::vector<std::wstring> splitedList;
	base::SplitString(accountList, '|', &splitedList);
	
	for (auto& account : splitedList)
	{
		m_accountList.insert(account);
	}

	resetComboxItems();

	// 读account
	std::wstring account_key = L"account";
	std::wstring account = ReadProFile(userDataKey.c_str(), account_key.c_str(), L"", 1024, m_iniFilePath.c_str(), false);
	//GetPrivateProfileString(userDataKey.c_str(), account_key.c_str(), L"", account, 1024, m_iniFilePath.c_str());
	
	if (account[0] != 0)
	{
		resetEditTextWithUser(account.c_str());
		m_loginTipsLabel->SetText(L"");
		m_loginIconLabel->SetVisible(false);
	}
	else 
	{
		resetDefaultState();
	}
}

void CLoginWnd::resetComboxItems()
{
	//m_accountCombobox->RemoveAll();
	//for (auto& account : m_accountList)
	//{
	//	CListLabelElementUI* comboboxItem = new CListLabelElementUI;
	//	comboboxItem->SetText(account.c_str());
	//	m_accountCombobox->Add(comboboxItem);
	//}

	//CListLabelElementUI* comboboxItem = new CListLabelElementUI;
	//comboboxItem->SetText(L"清除历史记录...");
	//m_accountCombobox->Add(comboboxItem);
}

void CLoginWnd::resetEditTextWithUser(LPCTSTR dwUser)
{
	m_userNameEdit->SetText(dwUser);
	std::wstring userNameKey = dwUser;
	std::wstring nameKey = L"is_save_password";
	std::wstring autoLoginKey = L"is_auto_login";
	std::wstring passwordKey = L"password";

	// ini中文件结构如下
	// [username加密字段]
	// user=1/0
	// is_auto_login=1/0
	// password=加密字段

	// 读是否选中保存密码
    std::wstring savePasswordBuffer = ReadProFile(userNameKey.c_str(), nameKey.c_str(), L"0", 200, m_iniFilePath.c_str(), false);
	//GetPrivateProfileString(userNameKey.c_str(), nameKey.c_str(), L"0", savePasswordBuffer, 200, m_iniFilePath.c_str());
	int isSavePassword = _ttoi(savePasswordBuffer.c_str());
	m_rememberPasswdOpt->Selected(isSavePassword == 1);

	// 读是否自动登录
	std::wstring autoLoginBuffer = ReadProFile(userNameKey.c_str(), autoLoginKey.c_str(), L"0", 200, m_iniFilePath.c_str(), false);
	//GetPrivateProfileString(userNameKey.c_str(), autoLoginKey.c_str(), L"0", autoLoginBuffer, 200, m_iniFilePath.c_str());
	int isAutoLogin = _ttoi(autoLoginBuffer.c_str());
	m_autoLoginOpt->Selected(isAutoLogin == 1);

	// 读密码
	std::wstring passwordBuffer = ReadProFile(userNameKey.c_str(), passwordKey.c_str(), L"", 1024, m_iniFilePath.c_str(), false);
	//GetPrivateProfileString(userNameKey.c_str(), passwordKey.c_str(), L"", passwordBuffer, 1024, m_iniFilePath.c_str());
	m_passwdEdit->SetText(passwordBuffer.c_str());
}

void CLoginWnd::setLoginButtonState(bool logining)
{
	if (logining)
	{
		m_loginBtn->SetEnabled(false);
		m_loginBtn->SetText(L"正在登录...");


		m_phoneLoginBtn->SetEnabled(false);
		m_phoneLoginBtn->SetText(L"正在登录...");
	}
	else
	{
		m_loginBtn->SetEnabled();
		m_loginBtn->SetText(L"登录");

		m_phoneLoginBtn->SetEnabled();
		m_phoneLoginBtn->SetText(L"登录");

	}
}

void CLoginWnd::registerUserAccount()
{
	if (!checkUserRegisterInfo())
	{
		return;
	}

	m_registerBtn->SetText(L"正在注册");
	m_registerBtn->SetEnabled(false);

	std::string uNameStr = wstringToString(m_registerAccount);
	std::string passwdStr = wstringToString(m_registerPasswd);
	std::string captchaStr = wstringToString(m_registerCaptcha);
	std::string passwordEncrypted = rsaEncryptUserPassword(m_registerPasswd);
	string* tmpCaptcha = new string;
	string* tmpUserName = new string;
	string* tmpPassword = new string;
	*tmpCaptcha = captchaStr;
	*tmpUserName = uNameStr;
	*tmpPassword = passwordEncrypted;
	
	RegisterInfo* registerInfo = new RegisterInfo;

	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([registerInfo, tmpUserName, tmpPassword, tmpCaptcha]()
	{
		*registerInfo = GetInterfaceLibraryInfo()->signUpInterface(*tmpUserName, *tmpPassword, *tmpCaptcha);
	}), base::LambdaClosure([&, registerInfo]()
	{
		if (registerInfo->statusCode == 104)
		{
			MyMessageBox::ShowMessageBox(m_hWnd, L"温馨提示：密码格式错误，密码为长度8-16位至少包含一个英文或特殊字符");

			m_registerBtn->SetText(L"注册");
			m_registerBtn->SetEnabled(true);

			delete registerInfo;
			return;
		}
		else
		{
			if (!registerInfo->info.empty())
			{
				m_registerTipsLabel->SetText(stringToWstring(registerInfo->info).c_str());
			}
			else
			{
				m_registerTipsLabel->SetText(L"发送注册请求失败，请重试");
			}

			if (registerInfo->statusCode == 200)
			{
				// 注册成功直接跳到登录界面自动登录
				switchPage(L"login_page", LOGIN_REGISTER_SWITCH);
				m_userNameEdit->SetText(m_registerAccount.c_str());
				m_passwdEdit->SetText(m_registerPasswd.c_str());
				setLoginButtonState(true);
				ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE,
					base::Bind(&CLoginWnd::beginLogin, base::Unretained(this)));
			}
		}


		m_registerBtn->SetText(L"注册");
		m_registerBtn->SetEnabled(true);

		delete registerInfo;
	}));
}

bool CLoginWnd::checkUserRegisterInfo(bool isClickedSendMsgBtn)
{
	bool isLegal = true;
	m_registerAccount = m_registerAccountEdit->GetText().GetData();
	m_registerPasswd = m_registerPasswordEdit->GetText().GetData();
	m_registerRepeatePasswd = m_registerRepeatPasswordEdit->GetText().GetData();
	m_registerCaptcha = m_registerCaptchaEdit->GetText().GetData();
	if (m_registerAccount.empty())
	{
		m_registerTipsLabel->SetText(L"账号不能为空");
		isLegal = false;
	}
	else if (m_registerPasswd.empty())
	{
		m_registerTipsLabel->SetText(L"密码不能为空");
		isLegal = false;
	}
	else if (m_registerPasswd != m_registerRepeatePasswd)
	{
		m_registerTipsLabel->SetText(L"两次输入密码不一致");
		isLegal = false;
	}
	else if (m_registerPasswd.size() < 8 || m_registerPasswd.size() > 16)
	{
		m_registerTipsLabel->SetText(L"密码长度为8-16位");
		isLegal = false;
	}

	if (!isClickedSendMsgBtn && m_registerCaptcha.empty())
	{
		m_registerTipsLabel->SetText(L"验证码不能为空");
		isLegal = false;
	}

	return isLegal;
}

void CLoginWnd::resetTimer(wstring lpPageName)
{
	if (lpPageName == L"phone_login_page")
	{
		KillTimer(m_pm.GetPaintWindow(), TIMER_ID_LOGIN_PROGRESS);
		m_currentLoginSendTime = g_sendMessageTime;
		m_sendMsgBtn->SetVisible(true);
		m_resendMsgBtn->SetVisible(false);
		m_resendMsgBtn->SetText(_T(""));
	}
	else if (lpPageName == L"register_page")
	{
		KillTimer(m_pm.GetPaintWindow(), TIMER_ID_REGISTER_PROGRESS);
		m_currentRegisterSendTime = g_sendMessageTime;
		m_registerSendMsgBtn->SetVisible(true);
		m_registerDisableBtn->SetVisible(false);
		m_registerDisableBtn->SetText(_T(""));
	}
	else if (lpPageName == L"reset_password_page")
	{
		KillTimer(m_pm.GetPaintWindow(), TIMER_ID_RESET_PASSWORD_PROGRESS);
		m_currentResetPasswordTime = g_sendMessageTime;
		m_resetSendMsgBtn->SetVisible(true);
		m_resetResendMsgBtn->SetVisible(false);
		m_resetResendMsgBtn->SetText(_T(""));
	}
}

void CLoginWnd::sendMessageCaptcha()
{
	std::string userPhoneNumber;
	if (m_currentPageName == L"register_page")
	{
		m_registerCaptchaEdit->SetText(L"");
		if (!checkUserRegisterInfo(true))
		{
			return;
		}
		::SendMessage(m_hWnd, WM_TIMER, TIMER_ID_REGISTER_PROGRESS, 0);
		SetTimer(m_hWnd, TIMER_ID_REGISTER_PROGRESS, 1000, NULL);
		m_registerSendMsgBtn->SetVisible(false);
		m_registerDisableBtn->SetVisible(true);
		userPhoneNumber = base::SysWideToNativeMB(m_registerAccount);
	}
	else if (m_currentPageName == L"phone_login_page")
	{
		m_captchaEdit->SetText(L"");
		if (m_phoneNumberEdit->GetText().GetLength() == 0)
		{
			m_phoneTipsLabel->SetText(L"手机号码不能为空");
			return;
		}
		::SendMessage(m_hWnd, WM_TIMER, TIMER_ID_LOGIN_PROGRESS, 0);
		m_sendMsgBtn->SetVisible(false);
		m_resendMsgBtn->SetVisible(true);
		SetTimer(m_hWnd, TIMER_ID_LOGIN_PROGRESS, 1000, NULL);
		userPhoneNumber = base::SysWideToNativeMB(m_phoneNumberEdit->GetText().GetData());
	}
	else if (m_currentPageName == L"reset_password_page")
	{
		m_resetCaptchaEdit->SetText(L"");
		if (m_resetPhoneNumberEdit->GetText().GetLength() == 0)
		{
			m_resetPhoneTipsLabel->SetText(L"手机号码不能为空");
			return;
		}
		::SendMessage(m_hWnd, WM_TIMER, TIMER_ID_RESET_PASSWORD_PROGRESS, 0);
		m_resetSendMsgBtn->SetVisible(false);
		m_resetResendMsgBtn->SetVisible(true);
		SetTimer(m_hWnd, TIMER_ID_RESET_PASSWORD_PROGRESS, 1000, NULL);
		userPhoneNumber = base::SysWideToNativeMB(m_resetPhoneNumberEdit->GetText().GetData());
	}

	if (userPhoneNumber.size() != 11 || !std::all_of(userPhoneNumber.begin(), userPhoneNumber.end(), ::isdigit))
	{
		LOG(INFO) << "the format of phone number is incorrect";

		if (m_currentPageName == L"register_page")
		{
			m_registerTipsLabel->SetText(L"手机号码格式错误！");
		}
		else if (m_currentPageName == L"phone_login_page")
		{
			m_phoneTipsLabel->SetText(L"手机号码格式错误！");
		}
		else if (m_currentPageName == L"reset_password_page")
		{
			m_resetPhoneTipsLabel->SetText(L"手机号码格式错误！");
		}
		else
		{
			m_phoneTipsLabel->SetText(L"请输入手机号码！");
			m_registerTipsLabel->SetText(L"请输入手机号码！");
		}
		killAllTimer();

		return;
	}

	TextMessageInfo* txtMsg = new TextMessageInfo;
	string* tmpUserPhone = new string;
	*tmpUserPhone = userPhoneNumber;
	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([txtMsg, tmpUserPhone]()
	{
		*txtMsg = GetInterfaceLibraryInfo()->requestMessageCode(*tmpUserPhone);
	}), base::LambdaClosure([&, txtMsg]()
	{
		//短信发送接口请求失败，重置定时器
		if (txtMsg->retCode != 200)
		{
			if (m_currentPageName == L"register_page")
			{
				m_registerTipsLabel->SetText(L"验证码发送失败，请稍后重试");
				resetTimer(L"register_page");
				LOG(INFO) << "request register catpcha failed, status code:" << txtMsg->retCode;
			}
			else if (m_currentPageName == L"phone_login_page")
			{
				m_phoneTipsLabel->SetText(L"验证码发送失败，请稍后重试");
				resetTimer(L"phone_login_page");
				LOG(INFO) << "request phone login captcha failed, status code:" << txtMsg->retCode;
			}
			else if (m_currentPageName == L"reset_password_page")
			{
				m_resetPhoneTipsLabel->SetText(L"验证码发送失败，请稍后重试");
				resetTimer(L"reset_password_page");
				LOG(INFO) << "request phone login captcha failed, status code:" << txtMsg->retCode;
			}
		}
		else
		{
			LOG(INFO) << "captcha response: " << txtMsg->responseMsg;
			if (!txtMsg->responseMsg.empty())
			{
				if (m_currentPageName == L"register_page")
				{
					m_registerTipsLabel->SetText(stringToWstring(txtMsg->responseMsg).c_str());
				}
				else if (m_currentPageName == L"phone_login_page")
				{
					m_phoneTipsLabel->SetText(stringToWstring(txtMsg->responseMsg).c_str());
					m_captchaResponseMsg = txtMsg->responseMsg;
				}
				else if (m_currentPageName == L"reset_password_page")
				{
					m_resetPhoneTipsLabel->SetText(stringToWstring(txtMsg->responseMsg).c_str());

					if (txtMsg->retCode == 200)
					{
						m_resetNextBtn->SetEnabled(true);
					}
				}
			}
			else
			{
				if (m_currentPageName == L"register_page")
				{
					m_registerTipsLabel->SetText(L"验证码发送失败，请稍后重试");
				}
				else if (m_currentPageName == L"phone_login_page")
				{
					m_phoneTipsLabel->SetText(L"验证码发送失败，请稍后重试");
				}
				else if (m_currentPageName == L"reset_password_page")
				{
					m_resetPhoneTipsLabel->SetText(L"验证码发送失败，请稍后重试");
				}
			}
		}

		if (txtMsg != nullptr)
		{
			delete txtMsg;
		}
	}));
}

void CLoginWnd::checkPhoneLoginData()
{
	if (m_phoneNumberEdit->GetText().GetLength() == 0)
	{
		m_phoneTipsLabel->SetText(L"手机号码不能为空");
		m_isAllowPhoneLogin = false;
		return;
	}

	if (m_captchaEdit->GetText().GetLength() == 0)
	{
		m_phoneTipsLabel->SetText(L"请输入手机验证码");
		m_isAllowPhoneLogin = false;
		return;
	}

	m_isAllowPhoneLogin = true;
	m_loginPhoneNunber = wstringToString(m_phoneNumberEdit->GetText().GetData());
	m_loginCaptcha = wstringToString(m_captchaEdit->GetText().GetData());

	m_captchaEdit->SetText(L"");

	m_phoneLoginBtn->SetEnabled(false);
	m_phoneLoginBtn->SetText(L"正在登录...");
}

std::string CLoginWnd::getUserAccount()
{
	return wstringToString(m_userName);
}

std::string CLoginWnd::getUserPassword()
{
	return wstringToString(m_password);
}

std::string CLoginWnd::getUserUuid()
{
	return m_userUuid;
}

std::string CLoginWnd::getUserInterim()
{
	return m_userInterim;
}

void CLoginWnd::resetPasswordOperation()
{
	if (m_resetPhoneNumberEdit->GetText().GetLength() != 11)
	{
		m_resetPasswdTipsLabel->SetText(L"请输入手机号码");
		return;
	}

	if (m_inputNewPasswdEdit->GetText().GetLength() != m_confirmPasswdEdit->GetText().GetLength())
	{
		m_resetPasswdTipsLabel->SetText(L"两次输入的密码不一致，请重新输入");
		return;
	}


	ResetPasswordInfo* txtMsg = new ResetPasswordInfo;
	
	string* tmpUserName = new string;
	string* tmpPasswd = new string;
	string* tmpCaptcha = new string;
	
	*tmpUserName = base::SysWideToNativeMB(m_resetPhoneNumberEdit->GetText().GetData());
	*tmpCaptcha = base::SysWideToNativeMB(m_resetCaptchaEdit->GetText().GetData());
	*tmpPasswd = rsaEncryptUserPassword(m_inputNewPasswdEdit->GetText().GetData());

	ThreadsManager::PostTaskAndReply(ThreadsManager::IO, FROM_HERE, base::LambdaClosure([txtMsg, tmpUserName, tmpPasswd, tmpCaptcha]()
	{
		*txtMsg = GetInterfaceLibraryInfo()->resetPasswordInterface(*tmpUserName, *tmpPasswd, *tmpCaptcha);
	}), base::LambdaClosure([&, txtMsg]()
	{
		if (txtMsg->statusCode == 104)
		{
			MyMessageBox::ShowMessageBox(m_hWnd, L"温馨提示：密码格式错误，密码为长度8-16位至少包含一个英文或特殊字符");
		}
		else 
		{
			if (!txtMsg->responseMsg.empty())
			{
				wstring errMsg = stringToWstring(txtMsg->responseMsg);
				m_resetPasswdTipsLabel->SetText(errMsg.c_str());
			}
			else
			{
				m_resetPasswdTipsLabel->SetText(L"重置密码失败，请重试");
			}
		} 
	}));
}

void CLoginWnd::beginCaptchaLogin()
{
	::SendMessage(m_hWnd, WM_BEGIN_CAPTCHA_LOGIN, 0, (LPARAM)0);
	
	if (m_isAllowPhoneLogin)
	{
		LOGICHANDLE loginHandle = GetInterfaceLibraryInfo();
		LoginInfo loginInfo;
		loginInfo = loginHandle->getLoginStatus(m_loginPhoneNunber, "", m_loginCaptcha);

		if (loginInfo.statusCode != 200)
		{
			m_phoneLoginResponseMsg = loginInfo.info;
			::SendMessage(m_hWnd, WM_AFTER_CAPTCHA_LOGIN, 0, (LPARAM)0);
		}
		else
		{
			setInfoAfterLogin(loginInfo);
			::SendMessage(m_hWnd, WM_SET_LOGIN_BUTTON_STATE, 0, (LPARAM)true);
		}

	}
}

void CLoginWnd::OnCheckUserAccount(int messageID)
{
	m_loginIconLabel->SetVisible(true);
	switch (messageID)
	{
	case EMPTY_USER_NAME:
		m_loginTipsLabel->SetText(L"账号不能为空！");
		break;
	case USER_NAME_FORMAT_ERROR:
		m_loginTipsLabel->SetText(L"您输入的账号格式有误！");
		break;
	case EMPTY_PASSWORD:
		m_loginTipsLabel->SetText(L"密码不能为空！");
		break;
	case ACCOUNT_NOT_EXIST:
		m_loginTipsLabel->SetText(L"账号不存在，请确认账号后重新登录！");
		break;
	case PASSWORD_ERROR:
		m_loginTipsLabel->SetText(L"密码错误，请确认密码后重新登录！");
		break;
	case NET_ERROR:
		m_loginTipsLabel->SetText(L"登录失败，请检查网络连接是否正常");
		break;
	case OTHER_PROBLEM:
	default:
		m_loginTipsLabel->SetText(L"登录失败，请确认账号密码是否正确");
		break;
	}
}

void CLoginWnd::setMainWindowInfo()
{
	ShowWindow(false);
	m_mainWindow->initMainWndData();
	m_mainWindow->ShowWindow(true);
	m_parentHWND->ShowWindow(true);
}

void CLoginWnd::setPhoneLoginAferInfo()
{
	m_phoneTipsLabel->SetText(stringToWstring(m_phoneLoginResponseMsg).c_str());

	m_phoneLoginBtn->SetEnabled(true);
	m_phoneLoginBtn->SetText(L"登录");
}

void CLoginWnd::setBottomPageStatus()
{
	bool isPageVisible = m_bottomPage->IsVisible();
	m_bottomPageBtn->SetVisible();
	spreadBottomPage(!isPageVisible);
}

void CLoginWnd::spreadBottomPage(bool isSpread)
{
	int newHeight = 482;
	if (!isSpread)
	{
		newHeight -= 82;
	}
	m_bottomPage->SetVisible(isSpread);
	ResizeClient(-1, newHeight);
}

void CLoginWnd::initBottomPage()
{
	wchar_t buffer[2] = { 0 };
	//GetPrivateProfileString(L"page_status", L"bottom_page_status", L"0", buffer, 2, m_iniFilePath.c_str());
	GetPrivateProfileString(
		encrypt::EncryptData(L"page_status").c_str(), 
		encrypt::EncryptData(L"bottom_page_status").c_str(), 
		L"0",
		buffer, 2, m_iniFilePath.c_str());
	
	spreadBottomPage(_ttoi(buffer) != 1);

	WritePrivateProfileString(
		encrypt::EncryptData(L"page_status").c_str(), 
		encrypt::EncryptData(L"bottom_page_status").c_str(), 
		L"1", 
		m_iniFilePath.c_str());
}

// 验证账号密码合法性
bool CLoginWnd::checkUserAccount()
{	
	m_userName = m_userNameEdit->GetText().GetData();

	if (m_userName.empty())
	{
		::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)ACCOUNT_NOT_EXIST);
		return false;
	}
	else if (m_userName.size() != 11 || !all_of(m_userName.begin(), m_userName.end(), ::isdigit))
	{
		::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)USER_NAME_FORMAT_ERROR);
		return false;
	}

	m_password = m_passwdEdit->GetText().GetData();
	if (m_password.empty())
	{
		::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)EMPTY_PASSWORD);
		return false;
	}

	return true;
}

std::string CLoginWnd::rsaEncryptUserPassword(wstring dwPassword)
{
	std::string pubKeyFilePath = base::SysWideToNativeMB(util::GetCurrentProcessRootDir()) + "\\pubkey.pem";
	// 对密码明文先进行RSA加密
	std::string rsaEncryptedPasswd = Base64UrlSafe::getInstance().encodeRSAKeyFile(pubKeyFilePath, wstringToString(dwPassword));
	// 对经过RSA加密的密文进行url安全的base64编码
	std::string base64EncodePasswd =  Base64UrlSafe::getInstance().base64Encode(rsaEncryptedPasswd);
	
	return base64EncodePasswd;
}

void CLoginWnd::smartRouteInitialization()
{
	SqliteManager::getInstance()->createSmartRouteTable();
	SqliteManager::getInstance()->getSmartRoute();
}

void CLoginWnd::startCheckVersionUpdates()
{
	UpgradeInfo upgradeInfo = GetInterfaceLibraryInfo()->getUpgradeInfo();
	//upgradeInfo.forceUp = 1;
	//upgradeInfo.latestVersion = "1.0.2";  
	//upgradeInfo.packageUrl = "http://cdn-pkg.vaiee.com/download/20190830/Installer.exe";
	if (upgradeInfo.latestVersion.compare(g_currentVersion) > 0 && upgradeInfo.forceUp == 1)
	{
		VLOG(0) << "force to update, force up " << upgradeInfo.forceUp;
		//强制更新
		wstring pUrl = stringToWstring(upgradeInfo.packageUrl);
		wstring rootDir = util::GetCurrentProcessRootDir() + L"\\updater.exe";
		HINSTANCE hRet = ::ShellExecute(m_hWnd, L"open", rootDir.c_str(), pUrl.c_str(), NULL, SW_SHOWNORMAL);

		if ((DWORD)hRet > 32)
		{
			Close(0L);
		}
		else
		{
			LOG(0) << "start update, shell execute return an error value: " << hRet;
		}
	}
	else
	{
		//log: no version to update
		VLOG(0) << "lastest version";
	}
}

void CLoginWnd::beginLogin()
{
	VLOG(0) << "begin to login";
	// 验证账号密码合法性
	if (!checkUserAccount())
	{
		LOG(ERROR) << "user account is illegal.";
		::SendMessage(m_hWnd, WM_SET_LOGIN_BUTTON_STATE, 0, (LPARAM)false);
		return;
	}

	// test 
	//LoginInfo testLg;
	//setInfoAfterLogin(testLg);
	//return;
	// end test

	//::SendMessage(m_hWnd, WM_SET_LOGIN_BUTTON_STATE, 0, (LPARAM)true);
	std::string user = wstringToString(m_userName);
	// 对用户密码明文进行加密编码处理
	std::string passwordEncrypted = rsaEncryptUserPassword(m_password);
	LOGICHANDLE loginHandle = GetInterfaceLibraryInfo();
	LoginInfo loginInfo;
	loginInfo = loginHandle->getLoginStatus(user, passwordEncrypted);
	
	//libcurl 状态码为6，网络问题
	if (loginInfo.retCode == 6)
	{
		::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)NET_ERROR);
		::SendMessage(m_hWnd, WM_SET_LOGIN_BUTTON_STATE, 0, (LPARAM)false);
		return;
	}

	// 登录接口返回码不是200，登录失败
	if (loginInfo.statusCode != 200 && loginInfo.statusCode != 110)
	{
		switch (loginInfo.statusCode)
		{
		case 112:
			::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)ACCOUNT_NOT_EXIST);
			break;
		case 113:
			::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)PASSWORD_ERROR);
			break;
		default:
			::SendMessage(m_hWnd, WM_CHECK_USER_ACCOUNT, 0, (LPARAM)OTHER_PROBLEM);
			break;
		}
		//setLoginButtonState(false);
		::SendMessage(m_hWnd, WM_SET_LOGIN_BUTTON_STATE, 0, (LPARAM)false);
		return;
	}

	if (loginInfo.statusCode == 110 && loginInfo.suspicious == 1)
	{
		// 登录过于频繁，需要输入验证码进行登录
		MyMessageBox::ShowMessageBox(m_hWnd, L"温馨提示：登录过于频繁，请使用手机短信验证码进行验证登录，点击确定将跳转到短信验证登录界面。");
		::SendMessage(m_hWnd, WM_SET_LOGIN_BUTTON_STATE, 0, (LPARAM)false);
		switchPage(L"phone_login_page", ACCOUNT_CAPTCHA_SWITCH);
		return;
	}

	setInfoAfterLogin(loginInfo);
}

void CLoginWnd::setInfoAfterLogin(LoginInfo lgInfo)
{
	//获取智能路由
	ThreadsManager::PostTask(ThreadsManager::IO, FROM_HERE, base::Bind(&CLoginWnd::smartRouteInitialization, base::Unretained(this)));

	//保存一份临时用户名和临时密码在用户本地
	WriteProFile(m_userName.c_str(), L"uuid", stringToWstring(lgInfo.uuid).c_str(), m_iniFilePath.c_str(), false);
	WriteProFile(m_userName.c_str(), L"interim", stringToWstring(lgInfo.interim).c_str(), m_iniFilePath.c_str(), false);

	//::SendMessage(m_hWnd, WM_SET_MAIN_WINDOW_INFO, 0, (LPARAM)0);

	//记录下用户登录的信息
	recordUserDataInfo();
	killAllTimer();
}

void CLoginWnd::killAllTimer()
{
	KillTimer(m_hWnd, TIMER_ID_REGISTER_PROGRESS);
	m_currentRegisterSendTime = g_sendMessageTime;
	m_registerSendMsgBtn->SetVisible(true);
	m_registerDisableBtn->SetVisible(false);
	m_registerDisableBtn->SetText(_T(""));

	KillTimer(m_hWnd, TIMER_ID_LOGIN_PROGRESS);
	m_currentLoginSendTime = g_sendMessageTime;
	m_sendMsgBtn->SetVisible(true);
	m_resendMsgBtn->SetVisible(false);
	m_resendMsgBtn->SetText(_T(""));

	
    KillTimer(m_hWnd, TIMER_ID_RESET_PASSWORD_PROGRESS);
	m_currentResetPasswordTime = g_sendMessageTime;
	m_resetSendMsgBtn->SetVisible(true);
	m_resetResendMsgBtn->SetVisible(false);
	m_resetResendMsgBtn->SetText(_T(""));
}

void CLoginWnd::OnSelectedChanged(TNotifyUI& notify)
{
	//if (notify.pSender == m_accountCombobox) 
	//{
	//	CDuiString account_name = m_accountCombobox->GetText();
	//	// 这里强制让登录按钮获取焦点，防止combox删除全部item以后还在获取消息
	//	m_loginBtn->SetFocus();

	//	if (account_name == L"清除历史记录...")
	//	{
	//		// 删除所有控件
	//		m_accountCombobox->RemoveAll();
	//		// 清除INI中所有user data和用户名信息
	//		deleteAllAccountsInfo();
	//		// 重置输入框信息
	//		resetDefaultState();

	//		CListLabelElementUI* combobox_item = new CListLabelElementUI;
	//		combobox_item->SetText(L"清除历史记录...");
	//		m_accountCombobox->Add(combobox_item);
	//	}
	//	else
	//	{
	//		resetEditTextWithUser(account_name);
	//	}

	//	m_comboboxFocus = true;
	//	m_accountCombobox->SelectItem(-1);
	//	// 切换账号或者清除账号，提示消失
	//	m_loginTipsLabel->SetText(L"");
	//}
}

void CLoginWnd::OnSetFocus(TNotifyUI& notify) 
{
	if (notify.pSender == m_userNameEdit) 
	{
		highlightControl(m_userNameEdit);
		//highlightControl(m_accountCombobox);
	}
	else if (notify.pSender == m_passwdEdit) 
	{
		highlightControl(m_passwdEdit);
	}
	else if (notify.pSender == m_phoneNumberEdit)
	{
		m_phoneTipsLabel->SetText(L"请输入您的手机号码");
	}
	else if (notify.pSender == m_captchaEdit && m_phoneNumberEdit->GetText().GetLength() != 0)
	{
		m_phoneTipsLabel->SetText(L"请输入验证码");
	}
	else if (notify.pSender == m_registerAccountEdit)
	{
		m_registerTipsLabel->SetText(L"请输入您的注册手机号码");
	}
	else if (notify.pSender == m_registerPasswordEdit)
	{
		m_registerTipsLabel->SetText(L"请输入密码");
	}
	else if (notify.pSender == m_registerRepeatPasswordEdit)
	{
		m_registerTipsLabel->SetText(L"请再次输入您的密码");
	}
	else if (notify.pSender == m_registerCaptchaEdit)
	{
		m_registerTipsLabel->SetText(L"请输入验证码");
	}
	//else if (notify.pSender == m_accountCombobox)
	//{
	//	// 当我们点击combo某一项的时候，我们会手动Set Focus到其他控件，但是
	//	// 当combo下拉框收起的时候，下拉框会主动将焦点设置回combo，所以我们
	//	// 在这里判断如果我们主动点击了combo item，在这个时机我们记录一下，
	//	// 如果是这个焦点操作是我们触发的，这个时候要模拟点击，将焦点设置回
	//	// Edit控件，并且这个时候必须异步操作，防止设置焦点递归.
	//	if (m_comboboxFocus)
	//	{
	//		MessageLoop::current()->PostTask(FROM_HERE, base::LambdaClosure([=]() 
	//		{
	//			resetFocus(true);
	//			m_comboboxFocus = false;
	//		}));
	//	}
	//}
}

void CLoginWnd::deleteAllAccountsInfo()
{
	std::wstring userDataKey = encrypt::EncryptData(L"user_data");
	WritePrivateProfileStruct(userDataKey.c_str(), NULL, NULL, 0, m_iniFilePath.c_str());

	for (auto& account : m_accountList)
	{
		WritePrivateProfileStruct(encrypt::EncryptData(account.c_str()).c_str(), NULL, NULL, 0, m_iniFilePath.c_str());
	}

	m_accountList.clear();
}

void CLoginWnd::highlightControl(CControlUI* control, bool highlight)
{
	DWORD color;
	if (highlight) 
	{
		color = 0xFFFF495F;
	}
	else
	{
		color = 0xFFB5B5B5;
	}

	control->SetBorderColor(color);
}

void CLoginWnd::setCommonInformation()
{
	auto loginInterface = GetInterfaceLibraryInfo();
	// 设置exe路径
	loginInterface->setExePath(base::SysWideToNativeMB(util::GetCurrentProcessRootDir()));
	// 设置版本信息
	loginInterface->setClientVersion(g_currentVersion.c_str());

	char sysInfo[100];
	SystemInfo sys;
	strcpy(sysInfo, sys.getSystemInfo().c_str());
	// 设置系统信息
	loginInterface->setSystemInfo(sysInfo);

	// 获取加密公钥
	GetInterfaceLibraryInfo()->getBase64EncodeChar();
}

void CLoginWnd::switchPage(LPCTSTR pagename, int switchType)
{
	m_currentPageName = pagename;
	switch (switchType)
	{
	case LOGIN_REGISTER_SWITCH:
	{
		m_switchPage->SelectItem(m_pm.FindControl(pagename));
		if (lstrcmp(pagename, L"login_page") == 0)
		{
			m_switchLoginPage->SelectItem(m_pm.FindControl(L"account_password_page"));
			m_currentPageName = L"account_password_page";
		}
		break;
	}
	case ACCOUNT_CAPTCHA_SWITCH:
	{
		m_switchLoginPage->SelectItem(m_pm.FindControl(pagename));
		m_phoneNumberEdit->SetText(m_userNameEdit->GetText().GetData());
		break;
	}
	default:
		break;
	}
}

void CLoginWnd::OnTextChanged(TNotifyUI & notify)
{
	// 如果用户名输入发生变化，那么清空密码信息
	if (notify.pSender == m_userNameEdit)
	{
		m_passwdEdit->SetText(L"");
		// 这里如果账号输入发生变化，那么给用户一个机会，让他能从Combo里面重新选择
		//m_accountCombobox->SelectItem(-1);
		m_loginTipsLabel->SetText(L"");
		m_loginIconLabel->SetVisible(false);
	}
}

void CLoginWnd::recordUserDataInfo()
{
	wstring dwUser = m_userNameEdit->GetText().GetData();
	
	auto size = m_accountList.size();
	m_accountList.insert(dwUser);
	// 如果新增了用户账号，那么这里需要刷新控件
	if (m_accountList.size() - size > 0) 
	{		
		resetComboxItems();
	}
	std::wstring accountListString;
	for (auto& account : m_accountList)
	{
		accountListString.append(account + L"|");
	}

	// 跨线程参数
	auto tp = std::make_tuple(
		m_rememberPasswdOpt->IsSelected(),
		m_autoLoginOpt->IsSelected(),
		dwUser,
		std::wstring(m_passwdEdit->GetText().GetData()),
		accountListString.substr(0, accountListString.size() - 1),
		m_iniFilePath
	);

	decltype(tp)* iniParam = new decltype(tp);
	*iniParam = tp;
	bool* isStartMainWindow = new bool(true);
	ThreadsManager::PostTaskAndReply(
		ThreadsManager::IO, FROM_HERE, base::LambdaClosure([isStartMainWindow, iniParam]() 
	{
		LPCTSTR isSavePasswordText = std::get<0>(*iniParam) ? L"1" : L"0";
		LPCTSTR isAutoLoginText = std::get<1>(*iniParam) ? L"1" : L"0";
		std::wstring& userName = std::get<2>(*iniParam);
		std::wstring password = L"";
		if (std::get<0>(*iniParam))
		{
			password = std::get<3>(*iniParam);
		}
		std::wstring& accountList = std::get<4>(*iniParam);
		std::wstring& iniPath = std::get<5>(*iniParam);
		// [user name]
		// name = 1/0
		WriteProFile(userName.c_str(), L"is_save_password", isSavePasswordText, iniPath.c_str(), false);
		// [user name]
		// pass = 1/0
		WriteProFile(userName.c_str(), L"is_auto_login", isAutoLoginText, iniPath.c_str(), false);
		// [userName]
		// password = xxxxx
		WriteProFile(userName.c_str(), L"password", password.c_str(), iniPath.c_str(), false);
		// [user data]
		// 当前选中用户
		// account = user name
		WriteProFile(L"user_data", L"account", userName.c_str(), iniPath.c_str(), false);
		// [user data]
		// accountlist = xxx|xxx|xxx
		WriteProFile(L"user_data", L"account_list", accountList.c_str(), iniPath.c_str(), false);
		delete iniParam;

		//TODO: 开线程游戏列表拉取

	}), base::LambdaClosure([&, isStartMainWindow]()
	{
		if (*isStartMainWindow)
		{
			setLoginButtonState(false);
			m_loginTipsLabel->SetText(L"");
			m_loginIconLabel->SetVisible(false);

			setMainWindowInfo();
			//ShowWindow(false);
			//m_mainWindow->initMainWndData();
			//m_mainWindow->ShowWindow(true);
			//m_parentHWND->ShowWindow(true);
		}
		delete isStartMainWindow;
		//TODO: 开线程检查更新
	}));
}

void CLoginWnd::showWindow()
{
	//resetDefaultState(); 切换账号至登录界面不清空原来的账号登录信息
	resetFocus(false);
	ShowWindow(SW_NORMAL);
	SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	SetWindowPos(m_hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
}

void CLoginWnd::resetDefaultState()
{
	m_userNameEdit->SetText(_T(""));
	m_passwdEdit->SetText(_T(""));
	m_rememberPasswdOpt->Selected(true);
	m_autoLoginOpt->Selected(false);
}

void CLoginWnd::resetFocus(bool simulateMouseClick)
{
	DuiLib::CControlUI* control = NULL;
	if (m_userNameEdit->GetText().IsEmpty() && !m_userNameEdit->IsFocused())
	{
		control = m_userNameEdit;
	}
	else if (m_passwdEdit->GetText().IsEmpty() && !m_passwdEdit->IsFocused())
	{
		control = m_passwdEdit;
	}

	if (control == NULL)
	{
		return;
	}

	if (simulateMouseClick)
	{
		auto rect = control->GetPos();
		SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKEWPARAM(rect.left + 2, rect.top + 2));
	}
	else
	{
		control->SetFocus();
	}
}

void CLoginWnd::OnKillFocus(TNotifyUI& notify)
{
	if (notify.pSender == m_userNameEdit) 
	{
		highlightControl(m_userNameEdit, false);
		//highlightControl(m_accountCombobox, false);
	}
	else if (notify.pSender == m_passwdEdit)
	{
		highlightControl(m_passwdEdit, false);
	}
}
