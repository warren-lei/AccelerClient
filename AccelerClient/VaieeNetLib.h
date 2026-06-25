#pragma once

#ifdef VAIEENET_EXPORTS
#define VAIEE_NET_DLL __declspec(dllexport)
#else
#define VAIEE_NET_DLL __declspec(dllimport)
#endif

#include <string>
#include <iostream>
#include <stdlib.h> // for atoi
#include <stdio.h>

#include "Mystring.h"
//---------------------------------接口定义
//---------------------------------接口定义
class VaieeVpnEvent
{
public:

	int mode = 0;		//加速模式
	unsigned int eventId;		//事件id
	bool isEvent = false;	//是否是事件
	bool error = false;    // true if error (fatal or nonfatal)
	bool fatal = false;    // 模式四有效true if fatal error (will disconnect)
	bool isSmartAccelerate = false; //是否是智能加速
	bool isAccelerateSuccess = false; //是否加速成功
	 std::string name;      // event name
	 std::string info;      // additional event info
	 std::string uuid;		//区分事件
	 std::string ipAddress;
	unsigned long  code;	//错误码 模式一、二、三
	unsigned long accelerateTime;	//加速时间
	unsigned long accelerateStayTime; //加速尝试时间
	explicit VaieeVpnEvent() :mode(0), error(false), fatal(false), code(0), eventId(0), isEvent(true), isSmartAccelerate(false), accelerateStayTime(0), isAccelerateSuccess(false), accelerateTime(0) {}
	VaieeVpnEvent& operator =(const VaieeVpnEvent& str)//赋值运算符
	{
		this->uuid = str.uuid;
		this->mode = str.mode;
		this->error = str.error;
		this->fatal = str.fatal;
		this->name = str.name;
		this->info = str.info;
		this->code = str.code;
		this->ipAddress = str.ipAddress;
		this->eventId = str.eventId;
		this->isEvent = str.isEvent;
		this->accelerateTime = str.accelerateTime;
		this->isSmartAccelerate = str.isSmartAccelerate;
		this->accelerateStayTime = str.accelerateStayTime;
		this->isAccelerateSuccess = str.isAccelerateSuccess;

		return *this;
	}

	~VaieeVpnEvent()
	{
		;
	}
};


// used to communicate extra details about successful connection
// (client reads)

typedef struct _VaieeVpnConnectionInfo
{
	bool succeeded;//是否获取成功，true成功,false错误
	Mystring user;//登录用户
	Mystring serverHost;//服务端主机名
	Mystring serverPort;//服务端端口
	Mystring serverProto;//服务端协议
	Mystring serverIp;//nas 节点Ip
	Mystring vpnIp4;//vpnip4的ip
	Mystring vpnIp4Mask;//
	Mystring vpnIp6;//vpnIp6的ip
	Mystring gw4;//ipv4的网关
	Mystring gw6;//ipv6的网关
	Mystring clientIp;//ip
	Mystring tunName;//虚拟网卡名字
	Mystring greTunnelIp;//gre端口IP
	Mystring gameServerIp;//游戏服务器IP

	_VaieeVpnConnectionInfo()//:greTunnelIp("49.51.36.185"), gameServerIp("49.51.133.192")
	{
	
	}
}_VaieeVpnConnectionInfo;

typedef struct VaieeVpnConnectionInfo
{
	bool succeeded;//是否获取成功，true成功,false错误
	std::string user;//登录用户
	std::string serverHost;//服务端主机名
	std::string serverPort;//服务端端口
	std::string serverProto;//服务端协议
	std::string serverIp;//nas 节点Ip
	std::string vpnIp4;//vpnip4的ip
	std::string vpnIp4Mask;//
	std::string vpnIp6;//vpnIp6的ip
	std::string gw4;//ipv4的网关
	std::string gw6;//ipv6的网关
	std::string clientIp;//ip
	std::string tunName;//虚拟网卡名字
	std::string greTunnelIp;//gre端口IP
	std::string gameServerIp;//游戏服务器IP

	VaieeVpnConnectionInfo()//:greTunnelIp("49.51.36.185"), gameServerIp("49.51.133.192")
	{

	}
}VaieeVpnConnectionInfo;

typedef void(*VaieeEventCallback)(
	const VaieeVpnEvent &event,
	unsigned long dwUser //用户数据
	);
	
	
//---------------------------------接口定义

VAIEE_NET_DLL void VaieeNet_createInstance();
VAIEE_NET_DLL void VaieeNet_releaseInstance(); 

VAIEE_NET_DLL void VaieeNet_Init();
VAIEE_NET_DLL void VaieeNet_DeInit();
VAIEE_NET_DLL void CreateDial(int SpeedMode, const char* server,
	const char* UserName, const char* PassWord, std::string &netDests, VaieeEventCallback eventFunc, unsigned long dwUser);
VAIEE_NET_DLL std::string getErrorMessage(unsigned int errorNumber);
VAIEE_NET_DLL void  StopDial();

VAIEE_NET_DLL VaieeVpnConnectionInfo QueryVaieeVpnConnectionInfo();
/*
* -1 网卡安装失败
* 0 网卡安装成功
* 1 网卡已经安装
*/
VAIEE_NET_DLL int install_tap_driver();
VAIEE_NET_DLL bool remove_tap_driver();
VAIEE_NET_DLL bool install_cert();
/*
*路由下发:
*0-->tunnel
*1-->network
*2-->deadroute
*/
VAIEE_NET_DLL void addRoute(const std::string &destAddress, const std::string &destMask, int type);
VAIEE_NET_DLL void deleteRoute(const std::string &destAddress, const std::string &destMask, int type);
