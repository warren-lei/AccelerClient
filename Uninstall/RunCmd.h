#ifndef _WIN_H_S
#define _WIN_H_S

#include <windows.h>
#include <shlobj.h>
#include <cstring>
#include <iostream>
#include <string>
#include <memory>
#include <functional>
#include <exception>

template<typename T>
using unique_ptr_del = std::unique_ptr<T, std::function<void(T*)>>;

class ScopedHANDLE
{
	ScopedHANDLE(const ScopedHANDLE&) = delete;
	ScopedHANDLE& operator=(const ScopedHANDLE&) = delete;

public:
	typedef HANDLE base_type;

	ScopedHANDLE() : handle(INVALID_HANDLE_VALUE) {}

	explicit ScopedHANDLE(HANDLE h)
		: handle(h)
	{
	}

	HANDLE release()
	{
		const HANDLE ret = handle;
		handle = nullptr;
		return ret;
	}

	bool defined() const
	{
		return handle != nullptr && handle != INVALID_HANDLE_VALUE;;
	}

	HANDLE operator()() const
	{
		return handle;
	}

	HANDLE* ref()
	{
		return &handle;
	}

	void reset(HANDLE h)
	{
		close();
		handle = h;
	}

	void reset()
	{
		close();
	}

	// unusual semantics: replace handle without closing it first
	void replace(HANDLE h)
	{
		handle = h;
	}

	bool close()
	{
		if (defined())
		{
			const BOOL ret = ::CloseHandle(handle);
			//OPENVPN_LOG("**** SH CLOSE hand=" << handle << " ret=" << ret);
			handle = nullptr;
			return ret != 0;
		}
		else
			return true;
	}

	~ScopedHANDLE()
	{
		close();
	}

	ScopedHANDLE(ScopedHANDLE&& other) noexcept
	{
		handle = other.handle;
		other.handle = nullptr;
	}

	ScopedHANDLE& operator=(ScopedHANDLE&& other) noexcept
	{
		close();
		handle = other.handle;
		other.handle = nullptr;
		return *this;
	}

private:
	HANDLE handle;
};

std::wstring StringToWstring(const std::string& s)
{
	size_t convertedChars = 0;
	std::string curLocale = setlocale(LC_ALL, NULL);   //curLocale="C"
	setlocale(LC_ALL, "chs");
	const char* source = s.c_str();
	size_t charNum = sizeof(char)*s.size() + 1;

	wchar_t* dest = new wchar_t[charNum];
	mbstowcs_s(&convertedChars, dest, charNum, source, _TRUNCATE);

	std::wstring result = dest;
	delete[] dest;
	setlocale(LC_ALL, curLocale.c_str());
	return result;
}


std::string WstringToString(const wchar_t* ws)
{
	size_t convertedChars = 0;
	std::string curLocale = setlocale(LC_ALL, NULL); //curLocale="C"
	setlocale(LC_ALL, "chs");
	size_t dByteNum = wcslen(ws) * sizeof(wchar_t) + 1;           //5

	char* dest = new char[dByteNum];
	wcstombs_s(&convertedChars, dest, dByteNum, ws, _TRUNCATE);
	std::string result = dest;
	delete[] dest;
	setlocale(LC_ALL, curLocale.c_str());
	return result;
}


inline std::string CallCmd(const std::string& cmd)
{
	const int waitTime = (15)*(1000);
	std::wstring cmdTemp = StringToWstring(cmd);

	// Set the bInheritHandle flag so pipe handles are inherited.
	SECURITY_ATTRIBUTES saAttr;
	saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
	saAttr.bInheritHandle = TRUE;
	saAttr.lpSecurityDescriptor = nullptr;

	// Create a pipe for the child process's STDOUT.
	ScopedHANDLE cstdout_r; // child write side
	ScopedHANDLE cstdout_w; // parent read side
	if (!::CreatePipe(cstdout_r.ref(), cstdout_w.ref(), &saAttr, 0))
	{
		printf("cannot create pipe for child stdout");
		return "";
	}
	// Ensure the read handle to the pipe for STDOUT is not inherited.
	if (!::SetHandleInformation(cstdout_r(), HANDLE_FLAG_INHERIT, 0))
	{
		printf("SetHandleInformation failed for child stdout pipe");
		return "";
	}
	// Set up members of the PROCESS_INFORMATION structure.
	PROCESS_INFORMATION piProcInfo;
	::ZeroMemory(&piProcInfo, sizeof(PROCESS_INFORMATION));

	// Set up members of the STARTUPINFO structure.
	// This structure specifies the STDIN and STDOUT handles for redirection.
	STARTUPINFOW siStartInfo;
	::ZeroMemory(&siStartInfo, sizeof(STARTUPINFO));
	siStartInfo.cb = sizeof(STARTUPINFO);
	siStartInfo.hStdError = cstdout_w();
	siStartInfo.hStdOutput = cstdout_w();
	siStartInfo.hStdInput = nullptr;
	siStartInfo.dwFlags |= (STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES);
	siStartInfo.wShowWindow = SW_HIDE;

	// Create the child process.
	if (!::CreateProcessW(nullptr,
		const_cast<LPWSTR>(cmdTemp.c_str()),    // command line
		nullptr,       // process security attributes
		nullptr,       // primary thread security attributes
		TRUE,          // handles are inherited
		0,             // creation flags
		nullptr,       // use parent's environment
		nullptr,       // use parent's current directory
		&siStartInfo,  // STARTUPINFO pointer
		&piProcInfo))  // receives PROCESS_INFORMATION
	{
		printf("cannot create process\n");
		return "";
	}

	// wrap handles to child process and its primary thread.
	ScopedHANDLE process_hand(piProcInfo.hProcess);
	ScopedHANDLE thread_hand(piProcInfo.hThread);

	// close child's end of stdout/stderr pipe
	cstdout_w.close();

	//std::cout << out << std::endl;
	// wait for child to exit
	if ((::WaitForSingleObject(process_hand(), waitTime) == WAIT_TIMEOUT) || (::WaitForSingleObject(process_hand(), waitTime) == WAIT_FAILED))
	{
		printf("WaitForSingleObject failed on child process handle");
		return "";
	}

	// read child's stdout
	const size_t outbuf_size = 512;
	char* outbuf = new char[outbuf_size];
	std::string out;

	while (true)
	{
		DWORD dwRead;
		if (!::ReadFile(cstdout_r(), outbuf, outbuf_size, &dwRead, nullptr))
			break;
		if (dwRead == 0)
			break;
		out += std::string(outbuf, dwRead);
	}
	delete[]outbuf;
	return out;
}

std::string trim(std::string &s)
{
	if (s.empty())return s;
	s.erase(0, s.find_first_not_of(" "));
	s.erase(s.find_last_not_of(" ") + 1);
	return s;
}

std::vector<std::string> splitString(std::string str, std::string par)
{
	std::vector<std::string> vec;
	vec.clear();
	std::string::size_type pos = 0, prev_pos = 0;//查找到的位置和前一个位置


	if (str.find(par, 0) == std::string::npos)//处理并没有分割符的情况
	{
		if (!trim(str).empty())
			vec.push_back(trim(str));
		return vec;
	}

	std::string strtmp;
	for (pos = str.find(par, 0); pos != std::string::npos; prev_pos = pos + par.size(), pos = str.find(par, pos + par.size()))
	{
		strtmp = str.substr(prev_pos, pos - prev_pos);
		if (!trim(strtmp).empty())
			vec.push_back(strtmp);
	}
	strtmp = str.substr(prev_pos, pos - prev_pos);
	if (!trim(strtmp).empty())
		vec.push_back(strtmp);

	return vec;
}


// ----------------------------------------------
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

inline BOOL IsWow64()
{
	BOOL bIsWow64 = FALSE;
	//IsWow64Process is not available on all supported versions of Windows.
	//Use GetModuleHandle to get a handle to the DLL that contains the function
	//and GetProcAddress to get a pointer to the function if available.
	try
	{
		typedef BOOL(WINAPI *LPFN_ISWOW64PROCESS) (HANDLE, PBOOL);
		LPFN_ISWOW64PROCESS fnIsWow64Process;
		fnIsWow64Process = (LPFN_ISWOW64PROCESS)GetProcAddress(
			GetModuleHandle(TEXT("kernel32")), "IsWow64Process");
		if (NULL != fnIsWow64Process)
		{

			if (!fnIsWow64Process(GetCurrentProcess(), &bIsWow64))
			{
				//handle error
			}
		}

	}
	catch (std::exception)
	{

	}
	return bIsWow64;
}

#endif
