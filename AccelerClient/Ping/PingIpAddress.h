#pragma once

#include <string>
#include <Windows.h>
#include <future>

extern int pingIpAddress(std::promise<int> &promiseObj, const std::string &dstAddress, const std::string &srcAddress);