// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             //  从 Windows 头文件中排除极少使用的信息
// Windows 头文件:
#include <windows.h>
#include <process.h>

// C 运行时头文件
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>


// TODO: 在此处引用程序需要的其他头文件
#include "UIlib.h"
using namespace DuiLib;

#ifdef _DEBUG
#   ifdef _UNICODE
#       pragma comment(lib, "DuiLib_d.lib")
#   else
#       pragma comment(lib, "DuiLibA_d.lib")
#   endif
#else
#   ifdef _UNICODE
#       pragma comment(lib, "DuiLib.lib")
#   else
#       pragma comment(lib, "DuiLibA.lib")
#   endif
#endif

#include "curl/curl.h"

#pragma comment( lib, "libcurl.lib" )
#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib,"winmm.lib")

#pragma comment(lib,"wldap32.lib")


#include <vector>

#ifdef _UNICODE 
	typedef std::wstring tstring;
#else
	typedef std::string tstring;
#endif

typedef std::vector<tstring> STRVECTOR;
typedef tstring::size_type STRPOS;

#include "SEA_Reg_Op.H"
SEA_Reg_Op m_reg;