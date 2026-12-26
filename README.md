# libsqlitecpp

## A free cross-platform SQLite C++ library

Copyright (C) 2024 Adam A. Jammary (Jammary Studio)

libsqlitecpp is a free cross-platform SQLite C++ library.

## 3rd Party Libraries

Library | Version | License
------- | ------- | -------
[SQLite](https://www.sqlite.org/) | [3.54.0](https://www.sqlite.org/2026/sqlite-autoconf-3540000.tar.gz) | [Public Domain](https://www.sqlite.org/copyright.html)

## Platform-dependent Include Headers

Platform | Header | Package
-------- | ------ | -------
Windows | windows.h | [DllMain](https://learn.microsoft.com/en-us/windows/win32/dlls/dllmain)

## Compilers and C++20

libsqlitecpp uses modern [C++20](https://en.cppreference.com/w/cpp/compiler_support#cpp20) features and requires the following minimum compiler versions.

Compiler | Version
-------- | -------
CLANG | 14
GCC | 13
MSVC | 2019

## How to build

SQLite must be built with [FTS5](https://sqlite.org/fts5.html#building_fts5_as_part_of_sqlite) support.

1. Build the [third-party libraries](#3rd-party-libraries) and place the them in a common directory.
1. Make sure you have [cmake](https://cmake.org/download/) installed.
1. Open a command prompt or terminal.
1. Create a **build** directory and enter it.
1. Run `cmake` to create a **Makefile**, **Xcode** project or **Visual Studio** solution based on your target platform.

```bash
mkdir build
cd build
```

### Android

Make sure you have [Android NDK](https://developer.android.com/ndk/downloads) installed.

```bash
cmake .. -G "Unix Makefiles" \
-D ANDROID_ABI="arm64-v8a" \
-D ANDROID_NDK="/path/to/ANDROID_NDK" \
-D ANDROID_PLATFORM="android-29" \
-D CMAKE_BUILD_TYPE=Release \
-D CMAKE_SYSTEM_NAME="Android" \
-D CMAKE_TOOLCHAIN_FILE="/path/to/ANDROID_NDK/build/cmake/android.toolchain.cmake" \
-D LSC_EXT_LIB_DIR="/path/to/libs"

make
```

### iOS

You can get the iOS SDK path with the following command: `xcrun --sdk iphoneos --show-sdk-path`

```bash
/Applications/CMake.app/Contents/bin/cmake .. -G "Xcode" \
-D CMAKE_BUILD_TYPE=Release \
-D CMAKE_OSX_ARCHITECTURES="arm64" \
-D CMAKE_OSX_DEPLOYMENT_TARGET="16.5" \
-D CMAKE_OSX_SYSROOT="/path/to/IOS_SDK" \
-D CMAKE_SYSTEM_NAME="iOS" \
-D IOS_SDK="iphoneos" \
-D LSC_EXT_LIB_DIR="/path/to/libs"

xcodebuild IPHONEOS_DEPLOYMENT_TARGET="16.5" -project sqlitecpp.xcodeproj -configuration Release
```

### macOS

You can get the macOS SDK path with the following command: `xcrun --sdk macosx --show-sdk-path`

```bash
/Applications/CMake.app/Contents/bin/cmake .. -G "Xcode" \
-D CMAKE_BUILD_TYPE=Release \
-D CMAKE_OSX_ARCHITECTURES="x86_64" \
-D CMAKE_OSX_DEPLOYMENT_TARGET="13.4" \
-D CMAKE_OSX_SYSROOT="/path/to/MACOSX_SDK" \
-D LSC_EXT_LIB_DIR="/path/to/libs"

xcodebuild MACOSX_DEPLOYMENT_TARGET="13.4" -project sqlitecpp.xcodeproj -configuration Release
```

### Linux

```bash
cmake .. -G "Unix Makefiles" \
-D CMAKE_BUILD_TYPE=Release \
-D LSC_EXT_LIB_DIR="/path/to/libs"

make
```

### Windows

```bash
cmake .. -G "Visual Studio 17 2022" \
-D CMAKE_BUILD_TYPE=Release \
-D LSC_EXT_LIB_DIR="/path/to/libs"

devenv.com sqlitecpp.sln -build "Release|x64"
```

## How to use

The first step is to run [LSC_OpenDatabase](#lsc_opendatabase) to open an existing database, or create a new one if it does not exist.

Make sure to call [LSC_CloseDatabase](#lsc_closedatabase) to cleanup all resources and close the library.

```cpp
try {
  LSC_OpenDatabase("/path/to/my_database.db");

  // Perform SQL operations by calling LSC_ methods.

  LSC_CloseDatabase();
} catch (const std::exception& e) {
  fprintf(stderr, "%s\n", e.what());
  LSC_CloseDatabase();
}
```

### Use the default key/value pair table

See [LSC_Get](#lsc_get) and [LSC_Set](#lsc_set) for more details.

```cpp
LSC_Set("my_key", "my value");

std::string myValue = LSC_Get("my_key");
```

### Create and use a custom table

See [LSC_TableCreate](#lsc_tablecreate), [LSC_TableInsertRow](#lsc_tableinsertrow) and [LSC_TableGetRows](#lsc_tablegetrows) for more examples.

```cpp
std::vector<LSC_ColumnDefinition> columns = {
  { .name = "my_column1" },
  { .name = "my_column2", .isNotNull = true, .isUnique = true }
};

LSC_TableCreate("my_table", columns);

std::vector<LSC_ColumnValue> row = {
  { .name = "my_column1", .value = "my value 1" },
  { .name = "my_column2", .value = "my value 2" }
};

LSC_TableInsertRow("my_table", row);

LSC_Query query = { .table = "my_table" };

std::vector<LSC_TableRow> rows = LSC_TableGetRows(query);
```

## API

### LSC_Comparison

```cpp
enum LSC_Comparison
{
  LSC_COMPARISON_CONTAINS,
  LSC_COMPARISON_EQUALS,
  LSC_COMPARISON_NOT_EQUALS,
  LSC_COMPARISON_IS_NULL,
  LSC_COMPARISON_IS_NOT_NULL,
  LSC_COMPARISON_GREATER_THAN,
  LSC_COMPARISON_GREATER_THAN_OR_EQUALS,
  LSC_COMPARISON_LESS_THAN,
  LSC_COMPARISON_LESS_THAN_OR_EQUALS
};
```

### LSC_DataType

```cpp
enum LSC_DataType
{
  LSC_DATA_TYPE_FLOAT,
  LSC_DATA_TYPE_INTEGER,
  LSC_DATA_TYPE_NULL,
  LSC_DATA_TYPE_TEXT
};
```

### LSC_Operation

```cpp
enum LSC_Operation
{
  LSC_OPERATION_AND,
  LSC_OPERATION_OR
};
```

### LSC_ColumnDefinition

```cpp
struct LSC_ColumnDefinition
{
  std::string name = ""; // Required

  LSC_DataType type = LSC_DATA_TYPE_TEXT;

  bool isUnique  = false;
  bool isNotNull = false;
};
```

### LSC_ColumnOrderBy

```cpp
struct LSC_ColumnOrderBy
{
  std::string name = ""; // Required

  bool isDescending = false;
};
```

### LSC_ColumnValue

```cpp
struct LSC_ColumnValue
{
  std::string name  = ""; // Required
  std::string value = "";

  LSC_Comparison comparison = LSC_COMPARISON_EQUALS;

  LSC_DataType type = LSC_DATA_TYPE_TEXT;
};
```

### LSC_Query

```cpp
struct LSC_Query
{
  std::string table = ""; // Required

  bool isDistinct = false;

  std::vector<std::string> selectColumns;

  LSC_WhereCondition whereCondition;

  LSC_SearchCondition searchCondition;

  std::vector<LSC_ColumnOrderBy> orderByColumns;

  int limit  = 100000;
  int offset = 0;
};
```

### LSC_SearchCondition

```cpp
struct LSC_SearchCondition
{
  std::string search = ""; // Required

  std::vector<std::string> columns;
};
```

### LSC_WhereCondition

```cpp
struct LSC_WhereCondition
{
  std::vector<LSC_ColumnValue> columns;

  LSC_Operation operation = LSC_OPERATION_AND;
};
```

### LSC_TableRow

```cpp
using LSC_TableRow = std::unordered_map<std::string, std::string>;
```

### LSC_OpenDatabase

```cpp
void LSC_OpenDatabase(const std::string& filePath);
```

Opens or creates the database file, also creates a default key/value pair table used by LSC_Get and LSC_Set.

Parameters

- **filePath** Full writable UTF8 database file path

Throws **runtime_error**

```cpp
LSC_OpenDatabase("/path/to/my_database.db");
```

### LSC_CloseDatabase

```cpp
void LSC_CloseDatabase();
```

Cleans up allocated resources and closes the database connection.

### LSC_Get

```cpp
std::string LSC_Get(const std::string& key);
```

Returns the value from the default key/value pair table (if key exists).

Throws **runtime_error**

```cpp
std::string myValue = LSC_Get("my_key");
```

### LSC_Set

```cpp
void LSC_Set(const std::string& key, const std::string& value);
```

Adds key to the default key/value pair table.

Throws **runtime_error**

```cpp
LSC_Set("my_key", "my value");
```

### LSC_Clear

```cpp
void LSC_Clear();
```

Deletes all the rows in the default key/value pair table.

Throws **runtime_error**

### LSC_TableCreate

```cpp
void LSC_TableCreate(const std::string& table, const std::vector<LSC_ColumnDefinition>& columns);
```

Table and column names must start with a letter, and may only contain letters, numbers and underscores.

Throws **runtime_error**

```cpp
std::vector<LSC_ColumnDefinition> columns;

columns.push_back({ .name = "my_column1" });
columns.push_back({ .name = "my_column2", .isNotNull = true, .isUnique = true });

LSC_TableCreate("my_table", columns);
```

### LSC_TableCreateIndex

```cpp
void LSC_TableCreateIndex(const std::string& table, const std::string& index, const std::vector<LSC_ColumnOrderBy>& columns);
```

Table, index and column names must start with a letter, and may only contain letters, numbers and underscores.

Throws **runtime_error**

```cpp
LSC_TableCreateIndex("my_table", "my_index_col1_asc",  {{ .name = "my_column1" }});
LSC_TableCreateIndex("my_table", "my_index_col2_desc", {{ .name = "my_column2", .isDescending = true  }});
```

### LSC_TableDelete

```cpp
void LSC_TableDelete(const std::string& table);
```

Throws **runtime_error**

### LSC_TableDeleteIndex

```cpp
void LSC_TableDeleteIndex(const std::string& index);
```

Throws **runtime_error**

### LSC_TableDeleteRow (row_id)

```cpp
void LSC_TableDeleteRow(const std::string& table, int64_t rowId);
```

Deletes a row by primary key ID.

Throws **runtime_error**

```cpp
LSC_TableDeleteRow("my_table", 1);
```

### LSC_TableDeleteRows (where_condition)

```cpp
int  LSC_TableDeleteRows(const std::string& table, const LSC_WhereCondition& whereCondition);
```

Deletes the rows that matches the where condition, and returns the number of rows deleted.

Throws **runtime_error**

```cpp
int rowsDeleted = LSC_TableDeleteRow("my_table", { .columns = {{ .name = "my_column2", .value = "my value 2" }} });
```

### LSC_TableDeleteRows

Deletes all the rows in the table.

```cpp
void LSC_TableDeleteRows(const std::string& table);
```

Throws **runtime_error**

### LSC_TableGetRow

```cpp
LSC_TableRow LSC_TableGetRow(const std::string& table, int64_t rowId);
```

Selects a row by primary key ID.

Throws **runtime_error**

```cpp
LSC_TableRow row = LSC_TableGetRow("my_table", 1);
```

### LSC_TableGetRowCount (table)

```cpp
size_t LSC_TableGetRowCount(const std::string& table);
```

Returns the number of rows in the table.

Throws **runtime_error**

### LSC_TableGetRowCount (query)

```cpp
size_t LSC_TableGetRowCount(const LSC_Query& query);
```

Returns the number of rows the query would return.

Throws **runtime_error**

### LSC_TableGetRows

```cpp
std::vector<LSC_TableRow> LSC_TableGetRows(const LSC_Query& query);
```

Throws **runtime_error**

```cpp
// SELECT * FROM my_table LIMIT 100000 OFFSET 0;

std::vector<LSC_TableRow> rows = LSC_TableGetRows({ .table = "my_table" });
```

```cpp
// SELECT DISTINCT my_column1,my_column2 FROM my_table WHERE my_column1='my value 1' ORDER BY my_column2 DESC LIMIT 10 OFFSET 10;

LSC_Query query = {
  .table         = "my_table",
  .isDistinct    = true,
  .selectColumns = { "my_column1", "my_column2" },
  .whereColumn   = { .name = "my_column1", .value = "my value 1" },
  .orderByColumn = { .name = "my_column2", .isDescending = true },
  .limit         = 10,
  .offset        = 10
};

std::vector<LSC_TableRow> rows = LSC_TableGetRows(query);
```

### LSC_TableInsertRow

```cpp
int64_t LSC_TableInsertRow(const std::string& table, const std::vector<LSC_ColumnValue>& columns);
```

Returns the primary key ID of the inserted row.

Throws **runtime_error**

```cpp
std::vector<LSC_ColumnValue> columns;

columns.push_back({ .name = "my_column1", .value = "my value 1" });
columns.push_back({ .name = "my_column2", .value = "my value 2" });

int64_t rowId = LSC_TableInsertRow("my_table", columns);
```

### LSC_TableRowExists

```cpp
bool LSC_TableRowExists(const std::string& table, const LSC_ColumnValue& whereColumn);
```

Returns true if a row with a matching column value already exists.

Throws **runtime_error**

```cpp
bool rowExists = LSC_TableRowExists("my_table", { .name = "my_column1", .value = "my value 1" });
```

### LSC_TableUpdateRow

```cpp
void LSC_TableUpdateRow(const std::string& table, const std::vector<LSC_ColumnValue>& columns, int64_t rowId);
```

Updates a row by primary key ID.

Throws **runtime_error**

```cpp
std::vector<LSC_ColumnValue> columns;

columns.push_back({ .name = "my_column1", .value = "my new value 1" });
columns.push_back({ .name = "my_column2", .value = "my new value 2" });

LSC_TableUpdateRow("my_table", columns, 1);
```
