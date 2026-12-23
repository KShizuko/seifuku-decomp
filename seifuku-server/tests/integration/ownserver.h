#ifndef OWNSERVER_H
#define OWNSERVER_H

#include <windows.h>
#include <string>
#include "mysql.h"

inline std::string OwnServerPath(const std::string& strPath)
{
	char sz[MAX_PATH * 2] = "";
	DWORD n = strPath.empty() ? 0 : ::GetFullPathNameA(strPath.c_str(), sizeof(sz), sz, NULL);
	std::string s = n && n < sizeof(sz) ? sz : "";
	while(!s.empty() && s[s.size() - 1] == '\\')
		s.resize(s.size() - 1);
	return s;
}

inline bool IsSameDataDir(const std::string& strA, const std::string& strB)
{
	std::string a = OwnServerPath(strA), b = OwnServerPath(strB);
	return !a.empty() && ::lstrcmpiA(a.c_str(), b.c_str()) == 0;
}

inline std::string OwnDataDir()
{
	HMODULE hDll = NULL;
	char sz[MAX_PATH * 2] = "";
	if(!::GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&OwnDataDir, &hDll)
			|| !::GetModuleFileNameA(hDll, sz, sizeof(sz) - 1))
		return "";
	return OwnServerPath(std::string(sz) + "\\..\\..\\..\\db\\data");
}

inline std::string OwnServerRefusal(MYSQL* h)
{
	std::string strDir;
	if(mysql_query(h, "SELECT @@datadir") == 0)
	{
		MYSQL_RES* res = mysql_store_result(h);
		MYSQL_ROW row = res ? mysql_fetch_row(res) : NULL;
		if(row && row[0])
			strDir = row[0];
		if(res)
			mysql_free_result(res);
	}
	if(IsSameDataDir(strDir, OwnDataDir()))
		return "";
	return "REFUSED: the MariaDB answering here is not this repository's. Its data folder is '" + strDir + "', ours '"
			+ OwnDataDir() + "'. Nothing was changed on it";
}

#endif
