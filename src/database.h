#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <sqlite3.h>

class Database {
public:
    // 构造函数：打开数据库文件，并初始化student表（如果不存在）
    Database(const std::string& filename);
    // 析构函数：关闭数据库连接
    ~Database();

    // 执行一条SQL语句（不返回结果，仅用于INSERT、UPDATE、DELETE等）
    bool execute(const std::string& sql);

    // 获取数据库连接指针（可能用于需要查询结果的操作，后续可以扩展）
    sqlite3* getConnection() const { return db; }

private:
    sqlite3* db;
};

#endif // DATABASE_H
