#if defined _windows && defined _DEBUG

#include <windows.h>
#include <CppUnitTest.h>
#include <libsqlitecpp.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LSC_UnitTest
{
    const std::string TestTable     = "Test_Table1";
    const int         TotalRowCount = 4;

    TEST_MODULE_INITIALIZE(Start)
    {
        try
        {
            HMODULE      hModule;
            static TCHAR moduleName;
            TCHAR        pathA[MAX_PATH + 1];

            GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, &moduleName, &hModule);
            GetModuleFileNameA(hModule, pathA, (MAX_PATH + 1));

            LSC_OpenDatabase(std::string(pathA).append(".test.db"));
        }
        catch (const std::exception& e)
        {
            Assert::Fail(ToString(e.what()).c_str());
        }
    }

    TEST_MODULE_CLEANUP(Quit)
    {
        LSC_CloseDatabase();
    }

	TEST_CLASS(Settings)
	{
        TEST_METHOD(Set)
        {
            try
            {
                LSC_Set("test;key", "test;value");
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(Get)
        {
            try
            {
                Set();

                auto value1 = LSC_Get("test;key");

                Assert::IsFalse(value1.empty());
                Assert::AreEqual("test;value", value1.c_str());

                auto value2 = LSC_Get("test_key");

                Assert::IsTrue(value2.empty());

                Clear();

                auto rowCount = LSC_TableGetRowCount("lsc_settings");

                Assert::AreEqual(0, (int)rowCount);

                value1 = LSC_Get("test;key");

                Assert::IsTrue(value1.empty());

            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(Clear)
        {
            try
            {
                LSC_Clear();
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }
	};

	TEST_CLASS(Table)
	{
        TEST_METHOD(CreateTable)
        {
            try
            {
                LSC_TableDelete(TestTable);

                std::vector<LSC_ColumnDefinition> columns;

                columns.push_back({ .name = "test_column1" });
                columns.push_back({ .name = "test_column2", .isUnique = true, .isNotNull = true });
                columns.push_back({ .name = "test_column_float",   .type = LSC_DATA_TYPE_FLOAT });
                columns.push_back({ .name = "test_column_integer", .type = LSC_DATA_TYPE_INTEGER });

                LSC_TableCreate(TestTable, columns);
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(CreateIndex)
        {
            try
            {
                CreateTable();

                LSC_TableCreateIndex(TestTable, "test_index_col1_desc", {{ .name = "test_column1",      .isDescending = true  }});
                LSC_TableCreateIndex(TestTable, "test_index_col3_asc",  {{ .name = "test_column_float", .isDescending = false }});
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(DeleteIndex)
        {
            try
            {
                CreateTable();
                CreateIndex();

                LSC_TableDeleteIndex("test_index_col1_desc");
                LSC_TableDeleteIndex("test_index_col3_asc");
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(InsertRow)
        {
            try
            {
                CreateTable();

                std::vector<LSC_ColumnValue> row1 = {
                    { .name = "test_column1", .value = "Test;Value1" },
                    { .name = "test_column2", .value = "Test;Value2" },
                    { .name = "test_column_float",   .value = "15.1",.type = LSC_DATA_TYPE_FLOAT },
                    { .name = "test_column_integer", .value = "15",  .type = LSC_DATA_TYPE_INTEGER },
                };

                auto rowId1 = LSC_TableInsertRow(TestTable, row1);

                Assert::AreEqual(1ll, rowId1);

                std::vector<LSC_ColumnValue> row2 = {
                    { .name = "test_column1", .value = "Test;Value1" },
                    { .name = "test_column2", .value = "Test;Value2A" },
                    { .name = "test_column_float",   .value = "1.5",.type = LSC_DATA_TYPE_FLOAT },
                    { .name = "test_column_integer", .value = "1",  .type = LSC_DATA_TYPE_INTEGER }
                };

                auto rowId2 = LSC_TableInsertRow(TestTable, row2);

                Assert::AreEqual(2ll, rowId2);

                std::vector<LSC_ColumnValue> row3 = {
                    { .name = "test_column1", .value = "Test;Value1" },
                    { .name = "test_column2", .value = "_Test%;%_Value_%_2A_" },
                    { .name = "test_column_float",   .value = "151.1",.type = LSC_DATA_TYPE_FLOAT },
                    { .name = "test_column_integer", .value = "151",  .type = LSC_DATA_TYPE_INTEGER }
                };

                auto rowId3 = LSC_TableInsertRow(TestTable, row3);

                Assert::AreEqual(3ll, rowId3);

                std::vector<LSC_ColumnValue> row4 = {
                    { .name = "test_column1", .type = LSC_DATA_TYPE_NULL },
                    { .name = "test_column2", .value = "Test;Value2C" },
                    { .name = "test_column_float",   .type = LSC_DATA_TYPE_NULL },
                    { .name = "test_column_integer", .type = LSC_DATA_TYPE_NULL }
                };

                auto rowId4 = LSC_TableInsertRow(TestTable, row4);

                Assert::AreEqual(4ll, rowId4);
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(UpdateRowFloat)
        {
            try
            {
                InsertRow();

                std::vector<LSC_ColumnValue> columns = {
                    { .name = "test_column_float", .value = "-15.1abc", .type = LSC_DATA_TYPE_FLOAT }
                };

                LSC_TableUpdateRow(TestTable, columns, 1);

                columns = {{ .name = "test_column_float", .value = "1.5 def", .type = LSC_DATA_TYPE_FLOAT }};

                LSC_TableUpdateRow(TestTable, columns, 2);

                auto row1 = LSC_TableGetRow(TestTable, 1);
                auto row2 = LSC_TableGetRow(TestTable, 2);

                Assert::AreEqual(5, (int)row1.size());
                Assert::AreEqual(5, (int)row2.size());

                Assert::AreEqual("-15.1", row1["test_column_float"].c_str());
                Assert::AreEqual("1.5",   row2["test_column_float"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(UpdateRowInteger)
        {
            try
            {
                InsertRow();

                std::vector<LSC_ColumnValue> columns = {
                    { .name = "test_column_integer", .value = "-15.1abc", .type = LSC_DATA_TYPE_INTEGER }
                };

                LSC_TableUpdateRow(TestTable, columns, 1);

                columns = {{ .name = "test_column_integer", .value = "1.5 def", .type = LSC_DATA_TYPE_INTEGER }};

                LSC_TableUpdateRow(TestTable, columns, 2);

                auto row1 = LSC_TableGetRow(TestTable, 1);
                auto row2 = LSC_TableGetRow(TestTable, 2);

                Assert::AreEqual(5, (int)row1.size());
                Assert::AreEqual(5, (int)row2.size());

                Assert::AreEqual("-15", row1["test_column_integer"].c_str());
                Assert::AreEqual("1",   row2["test_column_integer"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(UpdateRowNull)
        {
            try
            {
                InsertRow();
                InsertRow();

                std::vector<LSC_ColumnValue> columns = {{ .name = "test_column1", .type = LSC_DATA_TYPE_NULL }};

                LSC_TableUpdateRow(TestTable, columns, 1);

                columns = {{ .name = "test_column1", .type = LSC_DATA_TYPE_NULL }};

                LSC_TableUpdateRow(TestTable, columns, 2);

                auto row1 = LSC_TableGetRow(TestTable, 1);
                auto row2 = LSC_TableGetRow(TestTable, 2);

                Assert::AreEqual(5, (int)row1.size());
                Assert::AreEqual(5, (int)row2.size());

                Assert::AreEqual("", row1["test_column1"].c_str());
                Assert::AreEqual("", row2["test_column1"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(UpdateRowText)
        {
            try
            {
                InsertRow();

                std::vector<LSC_ColumnValue> columns;

                columns.push_back({ .name = "test_column1", .value = "new;Test;Value1" });
                columns.push_back({ .name = "test_column2", .value = "new;Test;Value2" });

                LSC_TableUpdateRow(TestTable, columns, 1);

                columns.clear();

                columns.push_back({ .name = "test_column1", .value = "new;Test;Value1" });
                columns.push_back({ .name = "test_column2", .value = "new;Test;Value2A" });

                LSC_TableUpdateRow(TestTable, columns, 2);

                auto row1 = LSC_TableGetRow(TestTable, 1);
                auto row2 = LSC_TableGetRow(TestTable, 2);

                Assert::AreEqual(5, (int)row1.size());
                Assert::AreEqual(5, (int)row2.size());

                Assert::AreEqual("new;Test;Value1",  row1["test_column1"].c_str());
                Assert::AreEqual("new;Test;Value2A", row2["test_column2"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(DeleteRowById)
        {
            try
            {
                InsertRow();

                LSC_TableDeleteRow(TestTable, 1);

                auto row1 = LSC_TableGetRow(TestTable, 1);

                Assert::IsTrue(row1.empty());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(DeleteRowsByValue)
        {
            try
            {
                InsertRow();

                auto rowsDeleted = LSC_TableDeleteRows(
                    TestTable,
                    { .columns = {{ .name = "test_column1", .value = "Test;Value1" }} }
                );

                Assert::AreEqual(3, rowsDeleted);
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(DeleteRows)
        {
            try
            {
                InsertRow();

                LSC_TableDeleteRows(TestTable);

                auto rows = LSC_TableGetRows({ .table = TestTable });

                Assert::IsTrue(rows.empty());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRow)
        {
            try
            {
                InsertRow();

                auto row = LSC_TableGetRow(TestTable, 1);

                Assert::AreEqual(5, (int)row.size());

                Assert::AreEqual("1",           row["id"].c_str());
                Assert::AreEqual("Test;Value1", row["test_column1"].c_str());
                Assert::AreEqual("Test;Value2", row["test_column2"].c_str());
                Assert::AreEqual("15",          row["test_column_integer"].c_str());
                Assert::AreEqual("15.1",        row["test_column_float"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsAll)
        {
            try
            {
                InsertRow();

                auto rows = LSC_TableGetRows({ .table = TestTable });

                Assert::AreEqual(TotalRowCount, (int)rows.size());

                Assert::AreEqual("Test;Value1",  rows[0]["test_column1"].c_str());
                Assert::AreEqual("Test;Value2A", rows[1]["test_column2"].c_str());
                Assert::AreEqual("151",          rows[2]["test_column_integer"].c_str());
                Assert::AreEqual("",             rows[3]["test_column_float"].c_str());

                rows = LSC_TableGetRows({ .table = TestTable, .orderByColumns = {{ .name = "test_column_integer" }} });

                Assert::AreEqual(TotalRowCount, (int)rows.size());

                Assert::AreEqual("",    rows[0]["test_column_integer"].c_str());
                Assert::AreEqual("1",   rows[1]["test_column_integer"].c_str());
                Assert::AreEqual("15",  rows[2]["test_column_integer"].c_str());
                Assert::AreEqual("151", rows[3]["test_column_integer"].c_str());

                rows = LSC_TableGetRows({ .table = TestTable, .orderByColumns = {{ .name = "test_column_float" }} });

                Assert::AreEqual(TotalRowCount, (int)rows.size());

                Assert::AreEqual("",      rows[0]["test_column_float"].c_str());
                Assert::AreEqual("1.5",   rows[1]["test_column_float"].c_str());
                Assert::AreEqual("15.1",  rows[2]["test_column_float"].c_str());
                Assert::AreEqual("151.1", rows[3]["test_column_float"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsSearch)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table = TestTable,
                    .searchCondition = {
                        .search  = "value2",
                        .columns = { "test_column2" }
                    }
                };

                // Should match only column2

                auto rowsMatch = LSC_TableGetRows(query);

                Assert::AreEqual(3, (int)rowsMatch.size());

                query.searchCondition.columns = { "test_column1" };

                // Should not match column1

                auto rowsNoMatch = LSC_TableGetRows(query);

                Assert::IsTrue(rowsNoMatch.empty());

                // Should match all columns in table

                query.searchCondition.columns = {};

                auto rowsMatchAllColumns = LSC_TableGetRows(query);

                Assert::AreEqual(3, (int)rowsMatch.size());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsSearchAndWhere)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table = TestTable,
                    .whereCondition  = {
                        .columns = {{ .name = "test_column1", .value = "Test;Value1" }}
                    },
                    .searchCondition = {
                        .search  = "value2",
                        .columns = { "test_column2" }
                    },
                    .orderByColumns = {{ .name = "test_column2", .isDescending = true }}
                };

                auto rows = LSC_TableGetRows(query);

                Assert::AreEqual(2, (int)rows.size());

                Assert::AreEqual("Test;Value2A", rows[0]["test_column2"].c_str());
                Assert::AreEqual("Test;Value2",  rows[1]["test_column2"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsWhereContains)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table = TestTable,
                    .selectColumns = { "test_column2" },
                    .whereCondition = {
                        .columns = {{ .name = "test_column2", .value = "Value", .comparison = LSC_COMPARISON_CONTAINS }}
                    },
                    .orderByColumns = {{ .name = "test_column2" }}
                };

                auto rows = LSC_TableGetRows(query);

                Assert::AreEqual(TotalRowCount, (int)rows.size());

                Assert::AreEqual("_Test%;%_Value_%_2A_", rows[0]["test_column2"].c_str());
                Assert::AreEqual("Test;Value2",          rows[1]["test_column2"].c_str());
                Assert::AreEqual("Test;Value2A",         rows[2]["test_column2"].c_str());
                Assert::AreEqual("Test;Value2C",         rows[3]["test_column2"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsWhereContainsSpecialCharacters)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table          = TestTable,
                    .selectColumns  = { "test_column2" },
                    .whereCondition = {
                        .columns = {{ .name = "test_column2", .value = ";%_Value_%_", .comparison = LSC_COMPARISON_CONTAINS }}
                    },
                    .orderByColumns = {{ .name = "test_column2" }}
                };

                auto rows = LSC_TableGetRows(query);

                Assert::AreEqual(1, (int)rows.size());

                Assert::AreEqual("_Test%;%_Value_%_2A_", rows[0]["test_column2"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsWhereEquals)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table          = TestTable,
                    .isDistinct     = true,
                    .selectColumns  = { "test_column2" },
                    .whereCondition = { .columns = {{ .name = "test_column2", .value = "Test;Value2A" }} },
                    .orderByColumns = {{ .name = "test_column2", .isDescending = true }},
                    .limit          = 1,
                    .offset         = 0
                };

                auto rows = LSC_TableGetRows(query);

                Assert::AreEqual(1, (int)rows.size());

                Assert::AreEqual("Test;Value2A", rows[0]["test_column2"].c_str());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsWhereNull)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table = TestTable,
                    .whereCondition = {
                        .columns = {
                            { .name = "test_column1", .comparison = LSC_COMPARISON_IS_NULL },
                            { .name = "test_column2", .value = "Test;Value2C" },
                            { .name = "test_column_float",   .comparison = LSC_COMPARISON_IS_NULL },
                            { .name = "test_column_integer", .comparison = LSC_COMPARISON_IS_NULL }
                        }
                    }
                };

                auto rows = LSC_TableGetRows(query);

                Assert::AreEqual(1, (int)rows.size());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(GetRowsWhereNotNull)
        {
            try
            {
                InsertRow();

                LSC_Query query = {
                    .table = TestTable,
                    .whereCondition = {
                        .columns = {
                            { .name = "test_column1", .value = "Test;Value1" },
                            { .name = "test_column2", .comparison = LSC_COMPARISON_IS_NOT_NULL },
                            { .name = "test_column_float",   .comparison = LSC_COMPARISON_IS_NOT_NULL },
                            { .name = "test_column_integer", .comparison = LSC_COMPARISON_IS_NOT_NULL }
                        }
                    }
                };

                auto rows = LSC_TableGetRows(query);

                Assert::AreEqual(3, (int)rows.size());
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(RowCount)
        {
            try
            {
                InsertRow();

                auto tableCount = LSC_TableGetRowCount(TestTable);

                Assert::AreEqual(TotalRowCount, (int)tableCount);

                LSC_Query query = {
                    .table          = TestTable,
                    .selectColumns  = { "test_column2" },
                    .whereCondition = { .columns = {{ .name = "test_column2", .value = "Test;Value2A" }} }
                };

                auto queryCount = LSC_TableGetRowCount(query);

                Assert::AreEqual(1, (int)queryCount);
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }

        TEST_METHOD(RowExists)
        {
            try
            {
                InsertRow();

                auto exists1 = LSC_TableRowExists(TestTable, { .name = "test_column1", .value = "Test;Value1" });
                auto exists2 = LSC_TableRowExists(TestTable, { .name = "test_column1", .value = "test;value3" });

                Assert::IsTrue(exists1);
                Assert::IsFalse(exists2);
            }
            catch (const std::exception& e)
            {
                Assert::Fail(ToString(e.what()).c_str());
            }
        }
    };
}

#endif
