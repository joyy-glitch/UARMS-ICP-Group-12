#include "common/DBConnection.h"
#include <iostream>

// Same connection settings on every laptop (see database/schema.sql, TEAM RULES section 3).
const std::string DBConnection::HOST = "tcp://127.0.0.1:3306";
const std::string DBConnection::DATABASE = "uarms";
const std::string DBConnection::USERNAME = "uarms_app";
const std::string DBConnection::PASSWORD = "Uarms#2026";
const std::string DBConnection::PLUGIN_DIR = "C:/Program Files/MySQL/MySQL Connector C++ 26.10/lib64/plugin";

std::unique_ptr<sql::Connection> DBConnection::connection;

sql::Connection* DBConnection::get()
{
    // Reuse the connection while it is still alive.
    if (connection && !connection->isClosed() && connection->isValid()) {
        return connection.get();
    }

    try {
        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        sql::ConnectOptionsMap options;
        options["hostName"] = sql::SQLString(HOST.c_str());
        options["userName"] = sql::SQLString(USERNAME.c_str());
        options["password"] = sql::SQLString(PASSWORD.c_str());
        options["schema"] = sql::SQLString(DATABASE.c_str());
        options["pluginDir"] = sql::SQLString(PLUGIN_DIR.c_str());
        connection.reset(driver->connect(options));
        return connection.get();
    }
    catch (sql::SQLException& e) {
        connection.reset();
        std::cout << "\n[!] Could not connect to MySQL. Start MySQL in the XAMPP Control Panel "
                  << "and check that the uarms database exists.\n";
        throw;  // the caller's try/catch prints e.what() and returns false
    }
}

void DBConnection::close()
{
    if (connection) {
        try {
            connection->close();
        }
        catch (sql::SQLException&) {
        }
        connection.reset();
    }
}

void DBConnection::rollback()
{
    if (!connection) {
        return;
    }
    try {
        connection->rollback();
        connection->setAutoCommit(true);
    }
    catch (sql::SQLException&) {
        // connection lost - the transaction is undone by MySQL anyway
    }
}

void DBConnection::printError(const sql::SQLException& e, const std::string& action)
{
    std::cout << "\n[!] Could not " << action << ".\n";

    switch (e.getErrorCode()) {
    case 1062:  // duplicate key
        std::cout << "    That value is already used by another record (e.g. the same email or username).\n";
        break;
    case 1451:  // row is still referenced by a child row
        std::cout << "    This record is still linked to other records (e.g. course registrations, grades or fees),\n"
                  << "    so it can't be deleted. Change its status instead.\n";
        break;
    case 1452:  // referenced row doesn't exist
        std::cout << "    A linked ID doesn't exist (e.g. the programme or department ID). Check the ID and try again.\n";
        break;
    default:
        break;
    }
    std::cout << "    MySQL said: " << e.what() << " (error " << e.getErrorCode() << ")\n";
}
