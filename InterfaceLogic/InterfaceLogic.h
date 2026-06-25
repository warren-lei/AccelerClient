#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>  

#ifdef LOGICLIBRARY_EXPORTS
#define LOGICAPI __declspec(dllexport)
#else
#define LOGICAPI __declspec(dllimport)
#endif

////////////////////////////////////////////////////////////////////////////////
#ifdef __cplusplus

// 注册接口信息
struct RegisterInfo
{
	int statusCode; //接口返回状态码
	std::string interim; //临时密码
	std::string uuid; //用户ID
	std::string info; //描述信息
	RegisterInfo()
		: statusCode(-1)
		, interim("")
		, uuid("")
		, info("")
	{

	}
};

// 登录接口信息
struct LoginInfo
{
	int statusCode; //接口返回状态码
	int retCode;
	int suspicious; //可疑操作 0-正常 1-异常,此时需要短信验证码
	std::string interim; //临时密码
	std::string uuid; //用户ID
	std::string info; //描述信息

	LoginInfo()
		: statusCode(-1)
		, retCode(200)
		, suspicious(0)
		, interim("")
		, uuid("")
		, info("")
	{
	}
};

// 充值密码信息
struct ResetPasswordInfo
{
	int retCode;
	int statusCode;
	std::string responseMsg;

	ResetPasswordInfo() : retCode(0), statusCode(0)
	{
	}
};

//临时账号和密码信息
struct InterimInfo
{
	std::string uuid;
	std::string interim;
};

// 发送验证码消息
struct TextMessageInfo
{
	int retCode;
	std::string responseMsg;

	TextMessageInfo() : retCode(0)
	{ }
};

// DNS服务器信息
struct DnsServerInfo
{
	std::string dns;
	int forward; // 是否展示直连点，0：不展示，1：展示
	int retCode;

	DnsServerInfo() : forward(0), retCode(0)
	{
	}
};

//路由信息
struct SmartRouteInfo
{
	std::string ipAddr;
	std::string mask;
	
	int routeStatus;
	int gameID;
	int id;
	int cidr;

	SmartRouteInfo()
		: routeStatus(1)
		, gameID(0)
		, id(0)
		, cidr(0)
	{ }
};

//更新接口信息
struct UpgradeInfo
{
	std::string packageUrl;
	std::string latestVersion;
	std::string details;
	std::string info;
	int forceUp; //是否强制升级

	UpgradeInfo() : forceUp(0)
	{ }
};

//节点获取接口信息
struct NodeServerInfo
{
	std::string serverIp;
	std::string serverName;
	std::string icmpIp; // 区服IP（非节点IP）
	int delay;
	int packetLoss;

	NodeServerInfo() : delay(10), packetLoss(0)
	{ }
};

// 公告信息
struct ClientNoticeInfo
{
	std::string content;
	std::string title;
	std::string url;
	int noticeID;
	int retCode;
	long long timestamp;
	long long deadline;

	ClientNoticeInfo() 
		: noticeID(0)
		, timestamp(0)
		, deadline(0)
		, retCode(0)
	{ }
};

// 会员信息
struct MemberInfo
{
	std::string deadline;
	std::string serverTime;
	std::string userName;
	long long restDays;
};

// 支付请求信息
struct PayRequestInfo
{
	int retCode;
	std::string userName; // 支付用户名
	std::string payee; // 收款方
	std::string qrUrl; // 生成二维码的链接
	std::string orderNumber; // 订单号

	PayRequestInfo() : retCode(0)
	{
	}
};

// 商品价格信息
struct PriceInfo
{
	std::string describe; // 活动描述
	int favorable; // 活动标记，1:展示标签，0：不展示
	int handsel; // 送的天数
	int payable; // 原价
	int payment; // 实际价格
	int retCode;

	PriceInfo() 
		: favorable(0)
		, handsel(0)
		, payable(0)
		, payment(0)
		, retCode(0)
	{

	}
};

struct CInterfaceLogicVirtual
{
	virtual RegisterInfo signUpInterface(std::string dwUser, std::string dwPass, std::string dwCaptcha) = 0;//用户注册接口
	virtual LoginInfo getLoginStatus(std::string dwUser, std::string dwPass, std::string dwCaptcha = "") = 0;
	virtual ResetPasswordInfo resetPasswordInterface(std::string dwUser, std::string dwPass, std::string dwCaptcha) = 0; // 重置密码接口
	virtual std::vector<SmartRouteInfo> getSmartRouteTable(int& maxVersion, int sVersion = 0) = 0;

	virtual std::vector<NodeServerInfo> getNodeSeverList(std::string pSeverName = "") = 0;
	virtual UpgradeInfo getUpgradeInfo() = 0;
	virtual MemberInfo getMemberInfo() = 0;

	virtual InterimInfo getInterimInfo() = 0;
	virtual TextMessageInfo requestMessageCode(std::string phoneNumber) = 0;//发送短信
	virtual DnsServerInfo getDnsServer(std::string lpServer) = 0; //获取DNS服务器

	virtual PayRequestInfo getUserPayInfo(std::string payWay, int iPayMode = 0) = 0; // 获取用户订单支付信息
	virtual int requeryPayStatus(std::string oderNumber) = 0; // 查询订单状态，状态未1表示订单支付成功
	virtual std::map<std::string, PriceInfo> getGoodsPriceInfo() = 0;

	virtual ClientNoticeInfo getClientNoticeInfo() = 0;

	virtual long long getTimeStamp() = 0;//获取时间戳
	virtual void setUserName(const char* userName) = 0;//获取用户名
	virtual void setUserpass(const char* userpass) = 0;
	virtual void setExePath(std::string exePath) = 0;//获取程序所在路径
	virtual void setSystemInfo(char* sysInfo) = 0;
	virtual void setClientVersion(const char* cVer) = 0;
	virtual std::string getBase64EncodeChar() = 0;

	virtual void release() = 0;
};

typedef CInterfaceLogicVirtual* LOGICHANDLE;

#else   // C

#endif // __cplusplus

////////////////////////////////////////////////////////////////////////////////
// 
#ifdef __cplusplus
#   define EXTERN_C     extern "C"
#else
#   define EXTERN_C
#endif // __cplusplus 

EXTERN_C
LOGICAPI
LOGICHANDLE
WINAPI
GetInterfaceLibraryInfo(
	VOID);

//EXTERN_C
//LOGICAPI
//VOID
//APIENTRY
//InterfaceLibraryRelease(
//	LOGICHANDLE handle);

////////////////////////////////////////////////////////////////////////////////
