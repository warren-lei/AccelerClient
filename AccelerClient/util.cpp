#include "stdafx.h"
#include "util.h"

#include <fstream>
#include <Netfw.h>
#include <ws2def.h>
#include <ws2ipdef.h>
#include <iphlpapi.h>
#include <wlanapi.h>

#include "base/file_util.h"
#include "base/logging.h"
#include "base/base_paths_win.h"
#include "base/path_service.h"
#include "base/stringprintf.h"
#include "base/sys_string_conversions.h"
#include "base/win/registry.h"
#include "base/win/scoped_handle.h"
#include "rapidxml/rapidxml.hpp"

#pragma comment(lib, "Wlanapi.lib")

// The traits class for Win32 WLAN handle that can be closed via WlanCloseHandle() API.
class WLANHandleTraits
{
public:
	typedef HANDLE Handle;

	// Closes the handle.
	static bool CloseHandle(HANDLE handle)
	{
		return ::WlanCloseHandle(handle, NULL) == ERROR_SUCCESS;
	}

	// Returns true if the handle value is valid.
	static bool IsHandleValid(HANDLE handle)
	{
		return handle != NULL && handle != INVALID_HANDLE_VALUE;
	}

	// Returns NULL handle value.
	static HANDLE NullHandle()
	{
		return NULL;
	}

private:
	DISALLOW_IMPLICIT_CONSTRUCTORS(WLANHandleTraits);
};

// The traits class for Win32 PMIB_IPINTERFACE_TABLE that can be closed via FreeMibTable() API.
class PMIB_IPINTERFACE_TABLE_Traits
{
public:
	typedef PMIB_IPINTERFACE_TABLE Handle;

	// Closes the handle.
	static bool CloseHandle(PMIB_IPINTERFACE_TABLE handle)
	{
		::FreeMibTable(handle);
		return true;
	}

	// Returns true if the handle value is valid.
	static bool IsHandleValid(Handle handle)
	{
		return handle != NULL;
	}

	// Returns NULL handle value.
	static Handle NullHandle()
	{
		return NULL;
	}

private:
	DISALLOW_IMPLICIT_CONSTRUCTORS(PMIB_IPINTERFACE_TABLE_Traits);
};

// The traits class for Win32 PWLAN_INTERFACE_INFO_LIST that can be closed via WlanFreeMemory() API.
class PWLAN_INTERFACE_INFO_LIST_Traits
{
public:
	typedef PWLAN_INTERFACE_INFO_LIST Handle;

	// Closes the handle.
	static bool CloseHandle(PWLAN_INTERFACE_INFO_LIST handle)
	{
		::WlanFreeMemory(handle);
		return true;
	}

	// Returns true if the handle value is valid.
	static bool IsHandleValid(Handle handle)
	{
		return handle != NULL;
	}

	// Returns NULL handle value.
	static Handle NullHandle()
	{
		return NULL;
	}

private:
	DISALLOW_IMPLICIT_CONSTRUCTORS(PWLAN_INTERFACE_INFO_LIST_Traits);
};


namespace util
{

	const std::wstring& GetCurrentImagePath()
	{
		static std::wstring exe_full_path;
		if (exe_full_path.empty())
		{
			TCHAR exe_path[MAX_PATH] = { 0 };
			::GetModuleFileName(NULL, exe_path, sizeof(exe_path));
			exe_full_path = exe_path;
		}
		return exe_full_path;
	}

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

	const std::wstring& GetUserConfigPath()
	{
		static std::wstring user_config_path;
		if (user_config_path.empty())
		{
			TCHAR exe_path[MAX_PATH] = { 0 };
			::GetModuleFileName(NULL, exe_path, sizeof(exe_path));
			user_config_path = exe_path;
			user_config_path = user_config_path.substr(0, user_config_path.rfind(L"\\"));
			user_config_path += L"\\config.ini";
		}
		return user_config_path;
	}

	std::wstring LogLastError(DWORD last_error)
	{
		std::wstring result;
		if (last_error == ERROR_SUCCESS)
		{
			return result;
		}

		LPVOID buf = NULL;
		wchar_t buffer[1024] = { 0 };
		if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			last_error,
			MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
			(LPTSTR)&buf,
			0,
			NULL))
		{
			std::wstringstream ss;
			ss << "GetLastError()=" << last_error << ", Error Message is: " << static_cast<wchar_t*>(buf);
			result = ss.str();
			::LocalFree(buf);
		}

		return result;
	}

	void LogCOMError(HRESULT hr)
	{
		std::wstring errorMsg;
		WORD facility = HRESULT_FACILITY(hr);
		CComPtr<IErrorInfo> iei;
		if (S_OK == GetErrorInfo(0, &iei) && iei)
		{
			// get the error description from the IErrorInfo 
			BSTR bstr = NULL;
			if (SUCCEEDED(iei->GetDescription(&bstr)))
			{
				// append the description to our label
				errorMsg = bstr;
				// done with BSTR, do manual cleanup
				::SysFreeString(bstr);
			}
		}
		else if (facility == FACILITY_ITF)
		{
			//interface specific - no standard mapping available
			errorMsg = _T("FACILITY_ITF - This error is interface specific. No further information is available.");
		}
		else
		{
			//attempt to treat as a standard, system error, and ask FormatMessage to explain it
			errorMsg = base::StringPrintf(L"HRESULT is: 0x%08lx ", hr);
			errorMsg += LogLastError(hr);
		}

		LOG(ERROR) << errorMsg.c_str();
	}

	std::vector<std::wstring> SearchSteamGames()
	{
		std::vector<std::wstring> steamGames;

		do
		{
			base::win::RegKey steamReg(HKEY_LOCAL_MACHINE, LR"(Software\Valve\Steam)", GENERIC_READ);
			if (!steamReg.Valid())
			{
				LOG(ERROR) << "open regedit table of steam failed";
				break;
			}

			std::wstring steamInstallPath;
			steamReg.ReadValue(L"InstallPath", &steamInstallPath);
			if (steamInstallPath.empty())
			{
				LOG(ERROR) << "steam install path is empty";
				break;
			}

			FilePath steamGamePath(steamInstallPath);
			if (!file_util::PathExists(steamGamePath))
			{
				LOG(ERROR) << "steam install path does not exist, path: " << steamGamePath.value();
				break;
			}

			steamGamePath = steamGamePath.Append(LR"(steamapps\common)");
			if (!file_util::PathExists(steamGamePath))
			{
				LOG(ERROR) << "steam game path does not exist, path" << steamGamePath.value();
				break;
			}

			file_util::FileEnumerator enumerator(steamGamePath, false, file_util::FileEnumerator::DIRECTORIES);
			FilePath next = enumerator.Next();
			while (!next.empty())
			{
				steamGames.push_back(next.BaseName().value());
				next = enumerator.Next();
			}
		} while (0);

		return steamGames;
	}

	std::vector<std::wstring> SearchOriginGames()
	{
		std::vector<std::wstring> originGames;

		do
		{
			// 先找到默认的Origin Games目录，这个目录一般和Origin目录放一起，这个是默认的下载目录，先去这里面找游戏
			base::win::RegKey originReg(HKEY_LOCAL_MACHINE, LR"(Software\Origin)", GENERIC_READ);
			if (!originReg.Valid())
			{
				LOG(ERROR) << "open regedit table of origin failed";
				break;
			}

			std::wstring client_path;
			originReg.ReadValue(L"ClientPath", &client_path);
			if (client_path.empty())
			{
				LOG(ERROR) << "origin client path is empty";
				break;
			}

			FilePath origin_game_path(client_path);
			origin_game_path = origin_game_path.DirName().DirName();
			if (!file_util::PathExists(origin_game_path))
			{
				break;
			}

			// 这个是默认的origin游戏存放目录
			origin_game_path = origin_game_path.Append(L"Origin Games");
			if (!file_util::PathExists(origin_game_path))
			{
				break;
			}

			file_util::FileEnumerator enumerator(origin_game_path, false, file_util::FileEnumerator::DIRECTORIES);
			FilePath next = enumerator.Next();
			while (!next.empty())
			{
				originGames.push_back(next.BaseName().value());
				next = enumerator.Next();
			}
		} while (0);

		do
		{
			// %appdata%/Origin/local.xml，这个是Origin的配置文件，如果用户设置了游戏目录，这里会有一项
			// <Setting key="DownloadInPlaceDir" value="E:\origin_games\" type="10"/>
			FilePath origin_config_path;
			if (!PathService::Get(base::DIR_APP_DATA, &origin_config_path))
			{
				break;
			}

			origin_config_path = origin_config_path.Append(L"Origin\\local.xml");
			if (!file_util::PathExists(origin_config_path))
			{
				break;
			}

			std::string xml_conent;
			if (!file_util::ReadFileToString(origin_config_path, &xml_conent) || xml_conent.empty())
			{
				break;
			}

			rapidxml::xml_document<> document;
			document.parse<0>(const_cast<char*>(xml_conent.c_str()));

			std::wstring user_setting_game_path;
			auto settings_node = document.first_node("Settings");
			if (!settings_node)
			{
				break;
			}
			for (auto node = settings_node->first_node("Setting"); node != nullptr; node = node->next_sibling())
			{
				auto key_attribute = node->first_attribute("key");
				if (key_attribute == nullptr)
				{
					continue;
				}

				if (strcmp(key_attribute->value(), "DownloadInPlaceDir") != 0)
				{
					continue;
				}

				auto value_attribute = node->first_attribute("value");
				if (value_attribute == nullptr)
				{
					break;
				}
				if (value_attribute->value() != nullptr)
				{
					user_setting_game_path = base::SysNativeMBToWide(value_attribute->value());
				}
				break;
			}

			if (user_setting_game_path.empty())
			{
				break;
			}

			file_util::FileEnumerator enumerator(FilePath(user_setting_game_path), false, file_util::FileEnumerator::DIRECTORIES);
			FilePath next = enumerator.Next();
			while (!next.empty())
			{
				originGames.push_back(next.BaseName().value());
				next = enumerator.Next();
			}
		} while (0);

		return originGames;
	}

	bool CreateFireWallRules(const FireWallInfo& firewallInfo)
	{
		CComPtr<INetFwPolicy2> iNetFirewallPolicy;
		auto hr = ::CoCreateInstance(__uuidof(NetFwPolicy2), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwPolicy2), (void**)&iNetFirewallPolicy);
		if (FAILED(hr))
		{
			LOG(ERROR) << "failed to create instance";
			LogCOMError(hr);
			return false;
		}

		CComPtr<INetFwRules> rules;
		hr = iNetFirewallPolicy->get_Rules(&rules);
		if (FAILED(hr))
		{
			LOG(ERROR) << L"failed to get firewall rules";
			LogCOMError(hr);
			return false;
		}

		bool isInboundCreated = false;
		CComBSTR inboundName = L"V速智能加速器_IN";
		
		//创建防火墙规则前先删除原有防火墙
		rules->Remove(L"vaiee_inbound");  //删除以前版本名字
		rules->Remove(L"V速智能加速器");  //删除以前版本名字
		rules->Remove(inboundName);

		CComPtr<INetFwRule> inboundRules;
		hr = rules->Item(inboundName, &inboundRules);
		if (FAILED(hr) || inboundRules == nullptr)
		{
			// 需要创建入站规则
			do
			{
				hr = ::CoCreateInstance(__uuidof(NetFwRule), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwRule), (void**)&inboundRules);
				if (FAILED(hr))
				{
					LOG(ERROR) << "failed to create instance of inbound rules";
					LogCOMError(hr);
					break;
				}
				hr = inboundRules->put_ApplicationName(CComBSTR(firewallInfo.application_path.c_str()));
				DCHECK(SUCCEEDED(hr));
				hr = inboundRules->put_Direction(NET_FW_RULE_DIRECTION::NET_FW_RULE_DIR_IN);
				DCHECK(SUCCEEDED(hr));
				hr = inboundRules->put_Description(CComBSTR(firewallInfo.description.c_str()));
				DCHECK(SUCCEEDED(hr));
				hr = inboundRules->put_Protocol(NET_FW_IP_PROTOCOL_ANY);
				DCHECK(SUCCEEDED(hr));
				hr = inboundRules->put_Enabled(VARIANT_TRUE);
				DCHECK(SUCCEEDED(hr));
				hr = inboundRules->put_Action(NET_FW_ACTION::NET_FW_ACTION_ALLOW);
				DCHECK(SUCCEEDED(hr));
				hr = inboundRules->put_Name(inboundName);
				DCHECK(SUCCEEDED(hr));
				hr = rules->Add(inboundRules);
				isInboundCreated = SUCCEEDED(hr);
				if (!isInboundCreated)
				{
					LOG(ERROR) << "failed to add inbound rules";
					LogCOMError(hr);
				}
			} while (0);
		}
		else
		{
			// 已经创建好规则了的话，将进程路径修改为当前打开的进程路径
			hr = inboundRules->put_ApplicationName(CComBSTR(firewallInfo.application_path.c_str()));
			isInboundCreated = true;
		}

		bool isOutboundCreated = false;
		CComBSTR outboundName = L"V速智能加速器_OUT";

		//创建防火墙规则前先删除原有防火墙
		rules->Remove(L"vaiee_outbound"); //删除以前版本名字
		rules->Remove(L"V速智能加速器"); //删除以前版本名字
		rules->Remove(outboundName);

		CComPtr<INetFwRule> outbound_rule;
		hr = rules->Item(outboundName, &outbound_rule);
		if (FAILED(hr) || outbound_rule == nullptr)
		{
			// 需要创建出站规则
			do
			{
				hr = ::CoCreateInstance(__uuidof(NetFwRule), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwRule), (void**)&outbound_rule);
				if (FAILED(hr))
				{
					LOG(ERROR) << "failed to create instance of outbound rules";
					LogCOMError(hr);
					break;
				}
				hr = outbound_rule->put_ApplicationName(CComBSTR(firewallInfo.application_path.c_str()));
				DCHECK(SUCCEEDED(hr));
				hr = outbound_rule->put_Direction(NET_FW_RULE_DIRECTION::NET_FW_RULE_DIR_OUT);
				DCHECK(SUCCEEDED(hr));
				hr = outbound_rule->put_Description(CComBSTR(firewallInfo.description.c_str()));
				DCHECK(SUCCEEDED(hr));
				hr = outbound_rule->put_Protocol(NET_FW_IP_PROTOCOL_ANY);
				DCHECK(SUCCEEDED(hr));
				hr = outbound_rule->put_Enabled(VARIANT_TRUE);
				DCHECK(SUCCEEDED(hr));
				hr = outbound_rule->put_Action(NET_FW_ACTION::NET_FW_ACTION_ALLOW);
				DCHECK(SUCCEEDED(hr));
				hr = outbound_rule->put_Name(outboundName);
				DCHECK(SUCCEEDED(hr));
				hr = rules->Add(outbound_rule);
				isOutboundCreated = SUCCEEDED(hr);
				if (!isOutboundCreated)
				{
					LOG(ERROR) << "failed to add outbound rules";
					LogCOMError(hr);
				}
			} while (0);
		}
		else
		{
			// 已经创建好规则了的话，将进程路径修改为当前打开的进程路径
			hr = outbound_rule->put_ApplicationName(CComBSTR(firewallInfo.application_path.c_str()));
			isOutboundCreated = true;
		}

		return isInboundCreated && isOutboundCreated;
	}

}  // namespace util
