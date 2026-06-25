#pragma once
#define SQLITE_HAS_CODEC

class SqliteManager
{
public:
	static SqliteManager* getInstance();
	~SqliteManager();

	int createSmartRouteTable();
	void getSmartRoute();
	void insertToSmartRouteTable(std::vector<SmartRouteInfo>& sVec);
	void strEscapeSmartRoute(SmartRouteInfo& sInfo);
	std::string retrieveRouteTable();
	int getDbVersion(LPCTSTR lpAppName, LPCTSTR lpKeyName);

private:
	SqliteManager();
	std::string getDatabase();
};