#pragma once

#include "resource.h"

const std::wstring& GetCurrentProcessRootDir()
{
	static std::wstring exe_path_dir;
	if (exe_path_dir.empty())
	{
		TCHAR exe_path[MAX_PATH] = { 0 };
		::GetModuleFileName(NULL, exe_path, sizeof(exe_path));
		exe_path_dir = exe_path;
		exe_path_dir = exe_path_dir.substr(0, exe_path_dir.rfind(L"\\"));
	}
	return exe_path_dir;
}