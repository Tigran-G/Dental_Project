#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Patient{
public:
    DB_Patient(sql::Connection* );
    
public:
    nlohmann::json Create_Patient(const nlohmann::json& json);
   
   
    nlohmann::json Show_Today_Patient(const nlohmann::json& json);
    nlohmann::json Show_Today_Patient_by_doctor_id(const nlohmann::json& json,int doctor_id);
    nlohmann::json Get_All_Patient_info(const nlohmann::json& json);
    nlohmann::json GetPatientCourses(const nlohmann::json& json); 
    nlohmann::json Search_Patient(const nlohmann::json& json);
    nlohmann::json get_patients_count_by_doctor_id(int doctor_id);
    nlohmann::json get_patients_count(const nlohmann::json& json);



private:
    sql::Connection* connection;
public:
};