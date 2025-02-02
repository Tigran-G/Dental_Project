#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Finance{
public:
    DB_Finance(sql::Connection* );
    
public:
    nlohmann::json AddPayment(const nlohmann::json& json);
    nlohmann::json GetPatientBalance(const nlohmann::json& json);
   
private:
    sql::Connection* connection;
public:
};