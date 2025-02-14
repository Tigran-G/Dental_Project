#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Course{
public:
    DB_Course(sql::Connection* );
    
public:

      // DB_Appointments
    nlohmann::json  AddCourse(const nlohmann::json& json);
    nlohmann::json  AssignProceduresToCourse(const nlohmann::json& json);
    nlohmann::json  GetCourseDetails(const nlohmann::json& json);
    nlohmann::json  Procedures_Appointments(int procedure_id, int appointment_id);
    nlohmann::json  GetActiveCoursePatient(int patient_id);


private:
    sql::Connection* connection;
public:
};