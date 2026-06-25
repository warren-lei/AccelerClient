#include "stdafx.h"
#include "SqliteManager.h"
#include "sqlite/sqlite3.h"
#include "util.h"
#include "base/sys_string_conversions.h"
#include <string>

#pragma comment(lib, "sqlite3.lib")

SqliteManager * SqliteManager::getInstance()
{
	static SqliteManager instance;
	return &instance;
}

SqliteManager::~SqliteManager()
{
}

SqliteManager::SqliteManager()
{
}

void SqliteManager::strEscapeSmartRoute(SmartRouteInfo& sInfo)
{
	sInfo.ipAddr = sqlite3_mprintf("%q", sInfo.ipAddr.c_str());
	sInfo.mask = sqlite3_mprintf("%q", sInfo.mask.c_str());
}

std::string SqliteManager::getDatabase()
{
	std::string exePath = base::SysWideToNativeMB(util::GetCurrentProcessRootDir());
	std::string dbPath = exePath + "\\vaiee.db";

	printf("data base path is: %s\n", dbPath.c_str());

	return stringToUTF8(dbPath);
}

int SqliteManager::getDbVersion(LPCTSTR lpAppName, LPCTSTR lpKeyName)
{
	TCHAR currentVersion[100] = L"";
	GetPrivateProfileString(lpAppName, lpKeyName, L"", currentVersion, 100, util::GetUserConfigPath().c_str());
	int mVerInt = 0;
	if (currentVersion == L"")
	{
		mVerInt = 0;
	}
	else
	{
		mVerInt = _wtoi(currentVersion);
	}

	return mVerInt;
}

void SqliteManager::getSmartRoute()
{
	int currentVerInt = getDbVersion(L"route_version", L"version");
	int maxVerInt = 0;

	// 记录第一次获取路由表的时间
	if (currentVerInt == 0)
	{
		time_t nowtime;
		nowtime = time(NULL); //获取当前系统时间戳，精确到秒
		WritePrivateProfileString(L"route_create_time", L"timestamp", std::to_wstring(nowtime).c_str(), util::GetUserConfigPath().c_str());
	}

	while (true)
	{
		//拉取路由表
		auto smartRouteInfo = GetInterfaceLibraryInfo()->getSmartRouteTable(maxVerInt, currentVerInt);

		if ((currentVerInt >= maxVerInt) || (smartRouteInfo.size() == 0))
		{
			break;
		}

		//每次获取到游戏列表信息就存入db
		insertToSmartRouteTable(smartRouteInfo);

		currentVerInt = getDbVersion(L"route_version", L"version");
	}
}

int SqliteManager::createSmartRouteTable()
{
	sqlite3* db;
	string sss = getDatabase();
	int res = sqlite3_open(getDatabase().c_str(), &db);

	// open database failed, using function sqlite3_open16()
	if (res)
	{
		res = sqlite3_open16(getDatabase().c_str(), &db);

		if (res)
		{
			//create db failed
			LOG(ERROR) << "Route table, open sqlite failed: " << sqlite3_errmsg16(db);
			return res;
		}
	}

	sqlite3_key(db, "VaieeSqlite04240", 16);

	char* sql;
	char* zErrMsg = 0;
	sql = "CREATE TABLE IF NOT EXISTS SMART_ROUTE(" \
		"ID            INT  PRIMARY KEY  NOT NULL," \
		"IP_ADDRESS    TEXT              NOT NULL," \
		"MASK          TEXT              NOT NULL,"
		"GAME_ID       INT               NOT NULL," \
		"ROUTE_STATUS  INT               NOT NULL," \
		"CIDR          INT               NOT NULL); ";

	res = sqlite3_exec(db, sql, 0, 0, &zErrMsg);

	if (res != SQLITE_OK)
	{
		fprintf(stderr, "SQL error: %s\n", zErrMsg);
		LOG(ERROR) << "SQL error: " << zErrMsg;
		sqlite3_free(zErrMsg);
	}
	else
	{
		fprintf(stdout, "smart table created successfully\n");
	}

	sqlite3_close(db);

	return res;
}

void SqliteManager::insertToSmartRouteTable(std::vector<SmartRouteInfo>& sVec)
{
	sqlite3 *db;
	int rc;

	/* Open database */
	rc = sqlite3_open(getDatabase().c_str(), &db);
	
	// open database failed, using function sqlite3_open16()
	if (rc)
	{
		rc = sqlite3_open16(getDatabase().c_str(), &db);

		if (rc)
		{
			//create db failed
			LOG(ERROR) << "Route table, open sqlite failed: " << unicode2Utf8(sqlite3_errmsg(db));
			return;
		}
	}

	sqlite3_key(db, "VaieeSqlite04240", 16);

	char *zErrMsg = 0;

	sqlite3_exec(db, "PRAGMA synchronous = OFF; ", 0, 0, 0);
	sqlite3_exec(db, "begin;", 0, 0, 0);
	sqlite3_stmt *stmt;
	const char* sql = "INSERT INTO SMART_ROUTE VALUES(?,?,?,?,?,?)";
	sqlite3_prepare_v2(db, sql, strlen(sql), &stmt, 0);

	for (auto& v : sVec)
	{
		sqlite3_reset(stmt);
		sqlite3_bind_int(stmt, 1, v.id);
		sqlite3_bind_text(stmt, 2, v.ipAddr.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text(stmt, 3, v.mask.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_int(stmt, 4, v.gameID);
		sqlite3_bind_int(stmt, 5, v.routeStatus);
		sqlite3_bind_int(stmt, 6, v.cidr);
		int stepRes = sqlite3_step(stmt);

		if (stepRes == SQLITE_CONSTRAINT)
		{
			std::string deleteSql = "DELETE FROM SMART_ROUTE WHERE ID = " + std::to_string(v.id);
			rc = sqlite3_exec(db, deleteSql.c_str(), 0, 0, &zErrMsg);
			sqlite3_step(stmt);
		}
	}
	sqlite3_finalize(stmt);
	int sRes = sqlite3_exec(db, "commit;", 0, 0, 0);

	if (sRes != SQLITE_OK)
	{
		fprintf(stderr, "SQL error: %s\n", zErrMsg);
		LOG(ERROR) << "SQL error: " << zErrMsg;
		sqlite3_free(zErrMsg);
	}
	else
	{
		fprintf(stdout, "Records created successfully\n");
	}

	sqlite3_close(db);
}

std::string SqliteManager::retrieveRouteTable()
{
	sqlite3 * db;
	char * sql;
	sqlite3_stmt * stmt;
	int row = 0;

	/* Open database */
	int rc = sqlite3_open(getDatabase().c_str(), &db);

	// open database failed, using function sqlite3_open16()
	if (rc)
	{
		rc = sqlite3_open16(getDatabase().c_str(), &db);

		if (rc)
		{
			LOG(ERROR) << "open database failed: " << unicode2Utf8(sqlite3_errmsg(db));
			return "";
		}
	}

	sqlite3_key(db, "VaieeSqlite04240", 16);

	sql = "SELECT * FROM SMART_ROUTE WHERE ROUTE_STATUS = 1";
	sqlite3_prepare_v2(db, sql, strlen(sql), &stmt, 0);

	std::string routeTable;
	while (1)
	{
		int s;

		s = sqlite3_step(stmt);
		if (s == SQLITE_ROW)
		{
			const unsigned char* ipAddrText;
			const unsigned char* maskText;
			const unsigned char* gameIDText;
			const unsigned char* routeStatusText;
			const unsigned char* cidr;
			
			ipAddrText = sqlite3_column_text(stmt, 1);
			maskText = sqlite3_column_text(stmt, 2);
			gameIDText = sqlite3_column_text(stmt, 3);
			routeStatusText = sqlite3_column_text(stmt, 4);
			cidr = sqlite3_column_text(stmt, 5);
			char routeStr[100];
			sprintf(routeStr, "%s %s %s/%s\n", ipAddrText, maskText, ipAddrText, cidr);

			routeTable.append(routeStr);

			//printf("%d: %s %s %s %s\n", row, ipAddrText, maskText, gameIDText, routeStatusText);
			row++;
		}
		else if (s == SQLITE_DONE)
		{
			printf("sqlite done.\n");
			break;
		}
		else
		{
			fprintf(stderr, "Failed.\n");
			LOG(ERROR) << "Error: sqlite failed.";
			break;
		}
	}
	sqlite3_close(db);

	return routeTable;
}