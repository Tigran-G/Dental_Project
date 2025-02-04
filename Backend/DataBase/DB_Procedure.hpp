#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Procedure{
public:
    DB_Procedure(sql::Connection* );
    
public:
    nlohmann::json AddProcedure_type(const nlohmann::json& json);
    nlohmann::json GetProcedures_type(const nlohmann::json& json);
    nlohmann::json UpdateProcedureStatus(const nlohmann::json& json);

    nlohmann::json AddProcedure(const nlohmann::json& json);


private:
    sql::Connection* connection;
public:
};