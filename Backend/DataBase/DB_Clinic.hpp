#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Clinic{
public:
    DB_Clinic(sql::Connection* );
    
public:

    nlohmann::json getClinicInfo(sql::Connection* connection, int clinic_id);

private:
    sql::Connection* connection;
public:
};