#include "stdafx.h"
#include "PingIpAddress.h"
#include "PingProxy.h"
#include "win.h"

#include <functional>

int pingLoopWithTimes(const std::function<int()> &hook, int times = 3)
{
	int index = 0;
	int result = 0;

	while (index < times)
	{
		result = hook();
		if (result != PingProxy::DEFAULT_PING_OUT_TIME)
		{
			break;
		}

		index++;
	};

	return result;
}

int pingIpAddress(std::promise<int> &promiseObj, const std::string & dstAddress, const std::string & srcAddress)
{
	int result = 0;
	PingProxy pingProxy;

	result = pingLoopWithTimes([&dstAddress, &srcAddress, &pingProxy]()
	{
		return pingProxy.pingIpAddress(dstAddress, srcAddress);
	});

	promiseObj.set_value(result); // 对promise对象设置ping值
	return result;
}