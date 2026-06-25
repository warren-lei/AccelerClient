#pragma once

// 所有的公共函数操作都放在这里面
namespace util
{

	// 获取当前进程全路径
	const std::wstring& GetCurrentImagePath();

	// 获取当前我们的exe运行根目录
	const std::wstring& GetCurrentProcessRootDir();

	// 获取user.ini文件目录.
	const std::wstring& GetUserConfigPath();

	// 将GetLastError返回值格式化成详细信息，并且LOG(ERROR)，
	// 如果是ERROR_SUCCESS的话，就不记录
	std::wstring LogLastError(DWORD e);

	void LogCOMError(HRESULT hr);

	// 搜索磁盘上安装的steam游戏
	std::vector<std::wstring> SearchSteamGames();

	// 搜索磁盘上安装的origin游戏
	std::vector<std::wstring> SearchOriginGames();

	struct FireWallInfo
	{
		std::wstring name;
		std::wstring description;
		std::wstring application_path;
	};
	// 创建防火墙入站/出站规则，根据传入的name，创建name_InBound_Rule和name_OutBound_Rule规则
	bool CreateFireWallRules(const FireWallInfo& firewallInfo);

	// 删除一个vector中所有的element
	template<class T>
	void DeleteElementInVector(const T& element, std::vector<T>* out)
	{
		auto it = out->begin();
		while (it != out->end())
		{
			if (*it == element)
			{
				it = out->erase(it);
			}
			else
			{
				++it;
			}
		}
	}

}  // namespace util.

