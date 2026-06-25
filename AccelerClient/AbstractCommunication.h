#pragma once
#include "stdafx.h"

struct _NodeServerInfo 
{
	int openVPort;//OPENVPN 端口
	int timeDelay; //节点延迟
	int packetLossRate; //丢包率
	std::wstring severName;//节点名称
	std::wstring severIP;//服务器IP

	_NodeServerInfo() 
		: openVPort(54)
		, timeDelay(5)
		, packetLossRate(0)
		, severName(L"")
		, severIP(L"")
	{ }
};


typedef void(*GetNodeCallBack)(
	vector<_NodeServerInfo> &data,
	unsigned long dwUser
	);

class AbstractCommunication
{
public:
	enum ACCELER_STATE
	{
		ACC_NORMAL = 0,//加速器处于未加速状态
		ACC_ACCELERATING,//加速器处于正在加速状态
		ACC_SUCCESS,//加速器处于加速成功状态
		ACC_TURN_INTO_NORMAL//加速器处于切换至未加速状态
	}accState;

public:
	virtual void showWindow(LPCTSTR page) = 0;
	virtual void hideWindow() = 0;
	virtual void reacceleration() = 0; //重新加速
	virtual bool getMainWndIsMin() = 0;
	virtual void setSpeedModeLabel(LPCTSTR lpMode) = 0;
	virtual void setNodeLabel() = 0;
	virtual void updateNodeMsg(GetNodeCallBack func, unsigned long dwUser, std::string lpServerName = "") = 0;
	virtual std::wstring getCurrentNodeName() = 0;  //当前加速节点名字
	virtual std::wstring getCurrentNodeIP() = 0;   //当前加速节点名字
	virtual void stopAccMsg() = 0;

};

class AbstractLoginMain 
{
public:
	virtual void showWindow() = 0;
};