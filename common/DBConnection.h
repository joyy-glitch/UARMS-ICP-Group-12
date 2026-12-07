#pragma once
#include <mysql/jdbc.h>
#include <memory>
#include <string>

class DBConnection {
public:
    static sql::Connection* get();

    static void close();

    static void rollback();

    static void printError(const sql::SQLException& e, const std::string& action);

private:
    static std::unique_ptr<sql::Connection> connection;

    static const std::string HOST;
    static const std::string DATABASE;
    static const std::string USERNAME;
    static const std::string PASSWORD;
    static const std::string PLUGIN_DIR;
};
