#include <iostream>
#include "sqlite3.h" // 包含 SQLite 头文件
#include <string>

using namespace std;

// 回调函数：用于处理 SELECT 查询的结果（每一行数据会触发一次该函数）
// 参数说明：
// - data：用户传入的自定义数据（这里传 cout 用于打印）
// - argc：查询结果的列数
// - argv：每一列的具体值（字符串数组）
// - azColName：每一列的列名（字符串数组）
static int selectCallback(void *data, int argc, char **argv, char **azColName)
{
    ostream &os = *(ostream *)data;
    // 遍历每一列，打印列名和值
    for (int i = 0; i < argc; i++)
    {
        os << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << "\t";
    }
    os << endl;
    return 0;
}

int main()
{
    sqlite3 *db;  // 数据库连接句柄
    char *errMsg; // 存储错误信息
    int rc;       // 返回码（0 表示成功）
    string sql;   // 存储 SQL 语句

    // 1. 打开/创建数据库（test.db，不存在则自动创建）
    rc = sqlite3_open("test.db", &db);
    if (rc != SQLITE_OK)
    {
        cerr << "打开数据库失败：" << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return -1;
    }
    cout << "成功打开/创建数据库！" << endl;

    // 2. 执行 SQL：创建表
    sql = "CREATE TABLE IF NOT EXISTS student ("
          "id INTEGER PRIMARY KEY AUTOINCREMENT, "
          "name TEXT NOT NULL, "
          "score INTEGER CHECK(score >= 0 AND score <= 100)"
          ");";
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        cerr << "创建表失败：" << errMsg << endl;
        sqlite3_free(errMsg); // 释放错误信息内存
    }
    else
    {
        cout << "表创建成功（或已存在）！" << endl;
    }

    // 3. 执行 SQL：插入数据
    sql = "INSERT INTO student (name, score) VALUES ('小明', 95), ('小红', 98);";
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK)
    {
        cerr << "插入数据失败：" << errMsg << endl;
        sqlite3_free(errMsg);
    }
    else
    {
        cout << "数据插入成功！" << endl;
    }

    // 4. 执行 SQL：查询数据（通过回调函数处理结果）
    cout << "\n查询结果：" << endl;
    sql = "SELECT * FROM student;";
    rc = sqlite3_exec(db, sql.c_str(), selectCallback, (void *)&cout, &errMsg);
    if (rc != SQLITE_OK)
    {
        cerr << "查询数据失败：" << errMsg << endl;
        sqlite3_free(errMsg);
    }

    // 5. 关闭数据库连接
    sqlite3_close(db);
    return 0;
}