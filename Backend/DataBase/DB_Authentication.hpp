#pragma once
#include "DB_Clinic.hpp"
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Authentication{
public:
    DB_Authentication(sql::Connection* );
    
public:

      // User authentication and create an account
    nlohmann::json login(const nlohmann::json& json);
    nlohmann::json Create_an_account(const nlohmann::json& json);
  
    
private:
    sql::Connection* connection;
public:
};