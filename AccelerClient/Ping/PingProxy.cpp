#include "stdafx.h"
#include "PingProxy.h"

PingProxy::PingProxy()
{
	m_hIcmpFile = ::IcmpCreateFile();
	if (m_hIcmpFile == INVALID_HANDLE_VALUE)
	{
		OEASYLOG_E("create Icmp handle failed \n");
	}
}

PingProxy::~PingProxy()
{
	if (m_hIcmpFile != INVALID_HANDLE_VALUE)
	{
		if (!::IcmpCloseHandle(m_hIcmpFile))
		{
			OEASYLOG_E("close icmp handle failed \n");
		}
	}
}

DWORD PingProxy::getCurrentTime()
{
	auto tt = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch());

	return static_cast<DWORD>(tt.count());
}

int PingProxy::pingIpAddress(const std::string &dstAddress, const std::string &srcAddress)
{
	int result = 0;
	DWORD dstAddr;
	DWORD srcAddr;
	CHAR pingBuffer[64];
	DWORD dwStatus = 0;
	DWORD lastError = 0;
	struct hostent *remoteHost = nullptr;

	PICMP_ECHO_REPLY icmpReply = (PICMP_ECHO_REPLY)GlobalAlloc(GMEM_FIXED | GMEM_ZEROINIT, sizeof(ICMP_ECHO_REPLY) + sizeof(pingBuffer));
	if (nullptr == icmpReply)
	{
		OEASYLOG_E("alloc icmp Reply buffer failed \n");

		return PingProxy::DEFAULT_PING_TIME_OUT_THRESHOLD;
	}

	remoteHost = gethostbyname(dstAddress.c_str());
	if (nullptr == remoteHost)
	{
		OEASYLOG_E("get dest addresss by name %s failed error number %lu \n", dstAddress.c_str(), result);

		dstAddr = inet_addr(dstAddress.c_str());
	}
	else
	{
		int index = 0;
		while (remoteHost->h_addr_list[index] != 0)
		{
			dstAddr = *((PDWORD)remoteHost->h_addr_list[index]);
			break;
		}
	}

	if (srcAddress.empty())
	{
		dwStatus = IcmpSendEcho(m_hIcmpFile, dstAddr, pingBuffer, sizeof(pingBuffer), NULL,
			icmpReply, sizeof(ICMP_ECHO_REPLY) + sizeof(pingBuffer), PingProxy::DEFAULT_PING_TIME_OUT_THRESHOLD);
		lastError = GetLastError();
	}
	else
	{
		srcAddr = inet_addr(srcAddress.c_str());
		dwStatus = IcmpSendEcho2Ex(m_hIcmpFile, nullptr, nullptr, nullptr, srcAddr, dstAddr, pingBuffer, sizeof(pingBuffer), NULL,
			icmpReply, sizeof(ICMP_ECHO_REPLY) + sizeof(pingBuffer), PingProxy::DEFAULT_PING_TIME_OUT_THRESHOLD);
		lastError = GetLastError();
	}

	if (0 != dwStatus)
	{
		int tripTime = icmpReply->RoundTripTime;
		GlobalFree(icmpReply);

		return tripTime;
	}
	else
	{
		OEASYLOG_E("send icmp failed status %lu dest address %s error code %lu \n", dwStatus, dstAddress.c_str(), lastError);
	}

	GlobalFree(icmpReply);

	return PingProxy::DEFAULT_PING_OUT_TIME;
}

