#include "database.h"
#include <iostream>

Database::Database(const std::string& filename) {
    // 打开数据库
    int rc = sqlite3_open(filename.c_str(), &db);
    if (rc) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        db = nullptr;
    } else {
        std::cout << "Opened database successfully" << std::endl;

        // 初始化student表（如果不存在）
        const char* createTableSQL = 
            "CREATE TABLE IF NOT EXISTS student ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL, "
            "age INTEGER, "
            "score REAL);";
        char* errMsg = nullptr;
        rc = sqlite3_exec(db, createTableSQL, nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL error: " << errMsg << std::endl;
            sqlite3_free(errMsg);
        }
    }
}

Database::~Database() {
    if (db) {
        sqlite3_close(db);
        std::cout << "Database closed" << std::endl;
    }
}

bool Database::execute(const std::string& sql) {
    if (!db) {
        std::cerr << "Database not open" << std::endl;
        return false;
    }
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}
