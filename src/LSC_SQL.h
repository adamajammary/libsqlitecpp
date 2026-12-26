#include "main.h"

#ifndef LSC_SQL_H
#define LSC_SQL_H

class LSC_SQL
{
private:
	LSC_SQL()  {}
	~LSC_SQL() {}

private:
	static const int maxRetries = 10;

public:
	static void          Bind(const LSC_ColumnValue& column, int position, sqlite3_stmt* statement);
	static void          Bind(const LSC_Query& query, sqlite3_stmt* statement);
	static int           Execute(const std::string& query);
	static int           Execute(sqlite3_stmt* statement);
	static int           Finalize(sqlite3_stmt* statement);
	static sqlite3_stmt* GetPreparedStatement(const std::string& query);
	static std::string   GetQueryFTS(const std::string& table, const std::vector<LSC_ColumnDefinition>& columns);
	static std::string   GetQueryTriggerDelete(const std::string& table, const std::vector<LSC_ColumnDefinition>& columns);
	static std::string   GetQueryTriggerInsert(const std::string& table, const std::vector<LSC_ColumnDefinition>& columns);
	static std::string   GetQueryTriggerUpdate(const std::string& table, const std::vector<LSC_ColumnDefinition>& columns);
	static int           GetResultInt(sqlite3_stmt* statement);
	static LSC_TableRow  GetRow(sqlite3_stmt* statement);
	static bool          GetRowExists(sqlite3_stmt* statement);
	static LSC_TableRows GetRows(sqlite3_stmt* statement);
	static std::string   GetSelect(const LSC_Query& query, bool noLimit = false);
	static std::string   GetValue(sqlite3_stmt* statement);
	static std::string   GetWhereCondition(const LSC_WhereCondition& whereCondition);
	static bool          IsValid(const std::string& value);

private:
	static std::string  getComparison(const LSC_ColumnValue& column);
	static std::string  getComparisonContains(const std::string& value);
	static std::string  getOperation(LSC_Operation operation);
	static LSC_TableRow getRow(sqlite3_stmt* statement);
	static std::string  getSearchValue(const LSC_SearchCondition& searchCondition);
	static std::string  getTextValue(const LSC_ColumnValue& column);
	static bool         isNullComparison(LSC_Comparison comparison);
};

#endif
