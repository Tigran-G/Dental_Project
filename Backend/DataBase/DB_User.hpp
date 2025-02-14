#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_User{
public:
    DB_User(sql::Connection* );
    
public:

    nlohmann::json Create_User(const nlohmann::json& json);
    nlohmann::json Create_Doctor(const nlohmann::json& json);
    nlohmann::json GetDoctors(const nlohmann::json& json);
    nlohmann::json GetDoctor_by_id(int doctor_id);

    std::string getCurrentDatabase(sql::Connection* conn);

    
private:
    sql::Connection* connection;
public:
};