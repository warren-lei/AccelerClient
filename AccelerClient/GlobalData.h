#pragma once

#include <mutex>
#include "base/sys_string_conversions.h"


class GlobalData
{
public:
	static GlobalData* getInstance();
	~GlobalData();

private:
	GlobalData();
	static GlobalData* s_gData;

	std::mutex m_mapMutex;
};


