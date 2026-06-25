#ifndef __SEA_REG_OP_H__
#define __SEA_REG_OP_H__

//windows头文件
#include "windows.h"
//STL头文件
#pragma warning (disable: 4786)
#include <vector>
#include <string>
using namespace std;

#ifdef _UNICODE
	typedef std::wstring	tstring;
#else
	typedef std::string		tstring;
#endif


typedef vector<tstring> STRVECTOR;

class SEA_Reg_Op
{

	/*****************************
	主键的定义与WINDOWS定义一致:
	HKEY_CLASSES_ROOT
	HKEY_CURRENT_CONFIG
	HKEY_CURRENT_USER
	HKEY_LOCAL_MACHINE
	HKEY_USERS
	*****************************/

public:

	/*********************************************************************************************************
	名称：EnumKey
	功能：枚举注册表键
	参数：p_MKey		-	主键
		  p_sSubKey		-	子键,例如"SOFTWARE\\XFS\\PHYSIC"
		  p_vKeys		-	枚举到的键名字符串列表
		  p_bCreate		-	如果路径不存在时,是否创建
	*********************************************************************************************************/
	static void EnumKey(HKEY p_MKey, TCHAR* p_sSubKey, STRVECTOR& p_vKeys, BOOL p_bCreate)
	{
		HKEY  hkey;
		DWORD dwDisposition;

		try {
			
			do {
				if (!RegOpenKeyEx(p_MKey, p_sSubKey, 0, KEY_ALL_ACCESS, &hkey))
					break;
				if (!p_bCreate)
					throw 0;
				if (RegCreateKeyEx(p_MKey, p_sSubKey, 0, _T(""), 0, KEY_ALL_ACCESS, NULL, &hkey, &dwDisposition))
					throw 0;
			} while (0);

			for (int idx=0;;idx++)
			{
				DWORD f_key_len = 1024;
				TCHAR f_key_name[1025] = _T("");
				if(RegEnumKeyEx(hkey, idx, f_key_name, &f_key_len, NULL, NULL, NULL, NULL))
					break;
				p_vKeys.push_back(f_key_name);
			}

			throw 1;

		} catch (int eret) {

			if (eret != 0)
				RegCloseKey(hkey);

		}
	}



	/*********************************************************************************************************
	名称：WriteValue
	功能：写注册表值
	参数：p_MKey		-	主键
		  p_sSubKey		-	子键,例如"SOFTWARE\\XFS\\PHYSIC\\NTEpp01"
		  p_sValue		-	项名,例如"DeviceDll"
		  p_sData		-	要写的值
		  p_bCreate		-	如果路径不存在时,是否创建
	*********************************************************************************************************/

	static void WriteValue(HKEY p_MKey, TCHAR* p_sSubKey, TCHAR* p_sValue, TCHAR* p_sData, BOOL p_bCreate)
	{
		HKEY  hkey;
		DWORD dwDisposition;

		try {
			
			do {
				if (!RegOpenKeyEx(p_MKey, p_sSubKey, 0, KEY_ALL_ACCESS, &hkey))
					break;
				if (!p_bCreate)
					throw 0;
				if (RegCreateKeyEx(p_MKey, p_sSubKey, 0, _T(""), 0, KEY_ALL_ACCESS, NULL, &hkey, &dwDisposition))
					throw 0;
			} while (0);
			
			RegSetValueEx(hkey, p_sValue, 0, REG_SZ, (LPBYTE)p_sData, (_tcslen(p_sData)+1)*sizeof(TCHAR));
			
			throw 1;

		} catch (int eret) {

			if (eret != 0)
				RegCloseKey(hkey);

		}
	}

	/*********************************************************************************************************
	名称：ReadValue
	功能：读注册表值
	参数：p_MKey		-	主键
		  p_sSubKey		-	子键,例如"SOFTWARE\\XFS\\PHYSIC\\NTEpp01"
		  p_sValue		-	项名,例如"DeviceDll"
		  p_sData		-	读到的值存储于该变量中
		  p_sDefault	-	如果不存在该路径或该项名或操作失败时则p_sData置为该默认值
		  p_bCreate		-	如果路径/项不存在时,是否创建,如果项不存在且创建,则值置为p_sDefault
	*********************************************************************************************************/
	static void ReadValue(HKEY p_MKey, TCHAR* p_sSubKey, TCHAR* p_sValue, TCHAR* p_sData, TCHAR* p_sDefault, BOOL p_bCreate)
	{
		HKEY  hkey;
		DWORD dwtype;
		DWORD dwretlen = 1024;
		DWORD dwDisposition;
		try {
			
			do {
				if (!RegOpenKeyEx(p_MKey, p_sSubKey, 0, KEY_ALL_ACCESS, &hkey))
					break;
				if (!p_bCreate)
					throw 1|0;
				if (RegCreateKeyEx(p_MKey, p_sSubKey, 0, _T(""), 0, KEY_ALL_ACCESS, NULL, &hkey, &dwDisposition))
					throw 1|0;
			} while (0);
			
			if (!RegQueryValueEx(hkey, p_sValue, NULL, &dwtype, (LPBYTE)p_sData, &dwretlen))
				throw 0|2;
			if (!p_bCreate)
				throw 1|2;

			RegSetValueEx(hkey, p_sValue, 0, REG_SZ, (LPBYTE)p_sDefault,  (_tcslen(p_sData)+1)*sizeof(TCHAR));
			
			throw 1|2;

		} catch (int eret) {

			if (eret & 1)
				//strcpy(p_sData, p_sDefault);

			if (eret & 2)
				RegCloseKey(hkey);

		}
	}

	/*********************************************************************************************************
名称：RemoveReg
功能：删键值
参数：p_MKey		-	主键
	  p_sSubKey		-	子键,例如"SOFTWARE\\XFS\\PHYSIC\\NTEpp01"
	  p_sValue		-	项名,例如"DeviceDll"
*********************************************************************************************************/

	static void RemoveRegValue(HKEY p_MKey, TCHAR* p_sSubKey,vector<TCHAR*> p_sValue)
	{
		HKEY  hkey;
		DWORD dwDisposition;
		bool bret;
		try {
				if (RegOpenKeyEx(p_MKey, p_sSubKey, 0, KEY_ALL_ACCESS, &hkey) == ERROR_SUCCESS)
				{
					for (int i=0;i<p_sValue.size();i++)
					{
						RegDeleteValue(hkey, p_sValue[i]);
					}
				}
		   }
		  catch (...) {
				RegCloseKey(hkey);
		  }
		  RegCloseKey(hkey);
	
	}


	/*********************************************************************************************************
名称：RemoveRegKey
功能：删键值
参数：p_MKey		-	主键
	  p_sSubKey		-	子键,例如"SOFTWARE\\XFS\\PHYSIC\\NTEpp01"
	  p_sValue		-	待删子键,例如"DeviceDll"
*********************************************************************************************************/
	static void RemoveRegKey(HKEY p_MKey, TCHAR* p_sSubKey, TCHAR* p_sdelSubKey)
	{
		HKEY  hkey;
		DWORD dwDisposition;
		bool bret;
		try {
			if (RegOpenKeyEx(p_MKey, p_sSubKey, 0, KEY_ALL_ACCESS, &hkey) == ERROR_SUCCESS)
			{
				RegDeleteKeyEx(hkey, p_sdelSubKey, KEY_WOW64_32KEY, 0);
			}
		}
		catch (...) {
			RegCloseKey(hkey);
		}
		RegCloseKey(hkey);
	}
};

#endif // #ifndef __SEA_REG_OP_H__