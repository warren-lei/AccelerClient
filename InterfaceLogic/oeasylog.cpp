#include "stdafx.h"
#include "oeasylog.h"

OeasyLog* OeasyLog::m_plog = NULL;
LogLevel OeasyLog::m_logLevel = INFO_LOG;

OeasyLog::OeasyLog()
{

}
OeasyLog::~OeasyLog()
{

}

void OeasyLog::setLogLevel(LogLevel level)
{
	m_logLevel = level;
}

#include <io.h>  
#include <direct.h>  
#define PATH_DELIMITER '\\' 
extern HMODULE m_hModule;

static bool createDirectory(const std::string folder)
{
	std::string folder_builder;
	std::string sub;
	sub.reserve(folder.size());
	for (auto it = folder.begin(); it != folder.end(); ++it)
	{
		//cout << *(folder.end()-1) << endl;  
		const char c = *it;
		sub.push_back(c);
		if (c == PATH_DELIMITER || it == folder.end() - 1)
		{
			folder_builder.append(sub);
			if (0 != ::_access(folder_builder.c_str(), 0))
			{
				// this folder not exist  
				if (0 != ::_mkdir(folder_builder.c_str()))
				{
					// create failed  
					return false;
				}
			}
			sub.clear();
		}
	}
	return true;
}

OeasyLog* OeasyLog::getInstance(std::string _path)
{
	if (m_plog == NULL)
	{
		m_plog = new OeasyLog;
		//std::string _dllPath = GetDllPath(m_hModule);
		std::string  path = _path + "\\log";
		bool ret = createDirectory(path);
		if (ret)
		{
			path += std::string("\\vaieelib.log");
			m_plog->CreateLogInstance(path);
		}
		else
		{
			path = _path + std::string(".\\vaieelib.log");
			m_plog->CreateLogInstance(path);
		}
	}
	return m_plog;
}

std::shared_ptr<spdlog::logger> OeasyLog::CreateLogInstance(string filepath, LogType  type)
{
	m_consol_logger = spdlog::stdout_color_mt("console");
	std::shared_ptr<spdlog::logger> ret = m_consol_logger;
	try
	{
		switch (type)
		{
		case Console_LOG:
			ret = spdlog::stdout_color_mt("console");
			break;
		case Rotating_LOG:
			// Create a file rotating logger with 1mb size max and 5 rotated files
			ret = spdlog::rotating_logger_mt("rotating", filepath, 1024 * 1024 * 1, 3);
			break;
		case Daily_LOG:
			// Create a daily logger - a new file is created every day on 2:30am
			ret = spdlog::daily_logger_mt("daily", filepath, 2, 30);
			break;
		default:
			break;
		}
	}
	catch (const spdlog::spdlog_ex& ex)
	{
		std::cout << "Log init failed: " << ex.what() << std::endl;
		//std::terminate();
	}
	m_cur_logger = ret;
	return ret;
}

void OeasyLog::Error(const char* filename, const int lineNo, const char* pchFormat, ...)
{
	char logBuf[MAX_LOG_RECORD_LEN] = { 0 };
	int strLen = 0;
	// 日志信息
	va_list list;
	va_start(list, pchFormat);
	strLen += vsnprintf(logBuf + strLen, MAX_LOG_RECORD_LEN, pchFormat, list);
	va_end(list);
#ifdef NDEBUG
	strLen += _snprintf(logBuf + strLen, MAX_LOG_RECORD_LEN, "[%s:%d]", filename, lineNo);
#endif



	if (m_consol_logger != m_cur_logger)
	{
		m_cur_logger->error("{}", logBuf);
		m_cur_logger->flush();
	}
	m_consol_logger->error("{}", logBuf);
	m_consol_logger->flush();

}

void OeasyLog::Info(const char* filename, const int lineNo, const char* pchFormat, ...)
{
	char logBuf[MAX_LOG_RECORD_LEN] = { 0 };
	int strLen = 0;
	// 日志信息
	va_list list;
	va_start(list, pchFormat);
	strLen += vsnprintf(logBuf + strLen, MAX_LOG_RECORD_LEN, pchFormat, list);
	va_end(list);
#ifdef NDEBUG
	strLen += _snprintf(logBuf + strLen, MAX_LOG_RECORD_LEN, " [%s:%d]", filename, lineNo);
#endif
	if (m_consol_logger != m_cur_logger)
	{
		m_cur_logger->info("{}", logBuf);
		m_cur_logger->flush();
	}
	m_consol_logger->info("{}", logBuf);
	m_consol_logger->flush();
}

void OeasyLog::Warn(const char* filename, const int lineNo, const char* pchFormat, ...)
{
	char logBuf[MAX_LOG_RECORD_LEN] = { 0 };
	int strLen = 0;
	// 日志信息
	va_list list;
	va_start(list, pchFormat);
	strLen += vsnprintf(logBuf + strLen, MAX_LOG_RECORD_LEN, pchFormat, list);
	va_end(list);
#ifdef NDEBUG
	strLen += _snprintf(logBuf + strLen, MAX_LOG_RECORD_LEN, " [%s:%d]", filename, lineNo);
#endif
	if (m_consol_logger != m_cur_logger)
	{
		m_cur_logger->warn("{}", logBuf);
		m_cur_logger->flush();
	}
	m_consol_logger->warn("{}", logBuf);
	m_consol_logger->flush();
}
