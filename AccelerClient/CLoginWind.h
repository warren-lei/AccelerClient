#pragma once
#include "stdafx.h"
#include "CMainWnd.h"
#include "base/bind.h"
#include "AbstractCommunication.h"
#include "ParentHWND.h"

#include <set>

#define TIMER_ID_REGISTER_PROGRESS (1000)
#define TIMER_ID_LOGIN_PROGRESS (1001)
#define TIMER_ID_RESET_PASSWORD_PROGRESS (1002)

const int g_sendMessageTime = 30; //发送短信限制时间（30s）

class CLoginWnd : public WindowImplBase, public AbstractLoginMain
{
public:
	CLoginWnd();
	~CLoginWnd();

public:
	void InitWindow();
	void Notify(TNotifyUI& msg);
	LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);

	LPCTSTR GetWindowClassName() const;
	CDuiString GetSkinFile();

	virtual LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, bool& bHandled);

public:
	// 设置登录按钮状态
	void setLoginButtonState(bool logining);
	// 注册
	void registerUserAccount();
	// 验证账号密码合法性
	bool checkUserAccount();
	// 开始账号密码登录
	void beginLogin();
	// 开始验证码登录
	void beginCaptchaLogin();
	//检查版本更新
	void startCheckVersionUpdates();
	void showWindow();
	// 账号、密码、两个复选框状态恢复到初始状态.
	void resetDefaultState();
	// 重置界面焦点，主要是输入框的焦点
	void resetFocus(bool simulateMouseClick);
	void initMainWindow();
	// 从ini文件中初始化界面的数据(combo, edit, option)
	void initControlStateFromIniFile();
	// 重置combo选择项的数据
	void resetComboxItems();
	// 检查用户名输入提示
	void resetEditTextWithUser(LPCTSTR dwUser);
	// 记录用户登录信息
	void recordUserDataInfo();
	// 删除配置文件中保存的所有账户密码信息和默认选中的用户
	void deleteAllAccountsInfo();
	// 高亮显示各种控件
	void highlightControl(CControlUI* control, bool highlight = true);
	// 设置一些公用的参数信息,比如exe路径，系统信息，mac等
	void setCommonInformation();
	// 切换页面
	void switchPage(LPCTSTR pagename, int switchType);
	// 对用户密码明文进行rsa加密
	std::string rsaEncryptUserPassword(wstring dwPassword);
	bool checkUserRegisterInfo(bool isClickedSendMsgBtn = false);
	void sendMessageCaptcha();
	void killAllTimer();
	void resetTimer(wstring lpPageName);
	void setInfoAfterLogin(LoginInfo lgInfo);
	void checkPhoneLoginData();
	std::string getUserAccount();
	std::string getUserPassword();
	std::string getUserUuid(); //获取用户UUID（临时用户名）
	std::string getUserInterim();//获取用户临时密码

	void resetPasswordOperation();
	
private:
	void OnTextChanged(TNotifyUI& notify);
	void OnSetFocus(TNotifyUI& notify);
	void OnSelectedChanged(TNotifyUI& notify);
	void OnKillFocus(TNotifyUI& notify);

	void OnCheckUserAccount(int messageID);
	void setMainWindowInfo();
	void setPhoneLoginAferInfo();
	void setBottomPageStatus();
	// 展开和收起底部页面
	void spreadBottomPage(bool isSpread = true);
	// 初始化底部展开页面数据
	void initBottomPage();
	void smartRouteInitialization();

private:
	CLabelUI* m_versionLabel;
	CTabLayoutUI* m_switchPage; //切换页面
	CTabLayoutUI* m_switchLoginPage; // 账号登录和验证码登录页面切换
	CButtonUI* m_minBtn;
	CButtonUI* m_closeBtn;
	/* 账号密码登录页面控件 */
	CButtonUI* m_loginBtn;
	CButtonUI* m_switchToPhoneLoginPageBtn;
	CEditUI* m_userNameEdit;
	CEditUI* m_passwdEdit;
	CLabelUI* m_loginTipsLabel;
	CLabelUI* m_loginIconLabel;
	CComboBoxUI* m_accountCombobox; //下拉选择历史账号的Combo（暂时不用）
	/* 手机验证码登录页面控件 */
	CButtonUI* m_phoneLoginBtn;
	CButtonUI* m_sendMsgBtn;
	CButtonUI* m_resendMsgBtn;
	CButtonUI* m_switchToAccountLoginPageBtn;
	CEditUI* m_phoneNumberEdit;
	CEditUI* m_captchaEdit;
	CLabelUI* m_phoneTipsLabel;
	/* 注册页面控件 */
	CEditUI* m_registerAccountEdit;
	CEditUI* m_registerPasswordEdit;
	CEditUI* m_registerRepeatPasswordEdit;
	CEditUI* m_registerCaptchaEdit;
	CButtonUI* m_registerBtn;
	CButtonUI* m_registerSendMsgBtn;
	CButtonUI* m_registerDisableBtn;
	CButtonUI* m_switchToLoginPageBtn;
	CLabelUI* m_registerTipsLabel;
	/* 底部账号密码选项页面控件 */
	CVerticalLayoutUI* m_bottomPage;
	CButtonUI* m_bottomPageBtn;
	CButtonUI* m_openRegisterPageBtn;
	CButtonUI* m_forgottonPasswdBtn;
	COptionUI* m_autoLoginOpt;
	COptionUI* m_rememberPasswdOpt;
	/*重置密码控件*/
	CButtonUI* m_resetNextBtn;
	CButtonUI* m_resetSendMsgBtn;
	CButtonUI* m_resetResendMsgBtn;
	CButtonUI* m_resetSwitchToLoginPageBtn;
	CEditUI* m_resetPhoneNumberEdit;
	CEditUI* m_resetCaptchaEdit;
	CLabelUI* m_resetPhoneTipsLabel;

	CButtonUI* m_resetConfirmBtn;
	CButtonUI* m_returnToLoginPageBtn;
	CEditUI* m_inputNewPasswdEdit;
	CEditUI* m_confirmPasswdEdit;
	CLabelUI* m_resetPasswdTipsLabel;

private:
	enum SwitchPageType
	{
		LOGIN_REGISTER_SWITCH = 0, //登录页面（密码登录和验证码登录页面）和注册页面切换
		ACCOUNT_CAPTCHA_SWITCH, //密码登录页面和验证码登录页面切换
	};

	enum UserAccountMessageType
	{
		EMPTY_USER_NAME = 0,  // 用户名为空
		USER_NAME_FORMAT_ERROR, // 用户名格式错误
		EMPTY_PASSWORD, // 密码为空
		ACCOUNT_NOT_EXIST, //账号不存在
		PASSWORD_ERROR, // 密码错误
		NET_ERROR, //网络问题
		OTHER_PROBLEM //其他错误
	};


private:
	wstring m_userName;
	wstring m_password;
	string m_userUuid;
	string m_userInterim;
	// 获取用户注册的账号密码，验证码
	wstring m_registerAccount;
	wstring m_registerPasswd;
	wstring m_registerRepeatePasswd;
	wstring m_registerCaptcha;
	// 获取用户进行验证码登录时候的手机号码及验证码
	string m_loginPhoneNunber;
	string m_loginCaptcha;
	string m_captchaResponseMsg;
	string m_phoneLoginResponseMsg;

	bool m_isAllowPhoneLogin;

	wstring m_currentPageName; // 当前页面名称
	scoped_ptr<CMainWnd> m_mainWindow;
	scoped_ptr<CSliderWnd> m_sliderWindow;
	scoped_ptr<ParentHWND> m_parentHWND;
	std::set<std::wstring> m_accountList;
	std::wstring m_iniFilePath;
	bool m_comboboxFocus;
	int m_currentRegisterSendTime;
	int m_currentLoginSendTime;
	int m_currentResetPasswordTime;

};