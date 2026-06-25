#include "stdafx.h"
#include "GlobalData.h"

// static
GlobalData* GlobalData::s_gData = new GlobalData();

GlobalData* GlobalData::getInstance()
{
	return s_gData;
}

GlobalData::GlobalData() 
{
}

GlobalData::~GlobalData() 
{
}
