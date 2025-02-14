#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Appointments{
public:
    DB_Appointments(sql::Connection* );
    
public:

      // DB_Appointments
    nlohmann::json  AddAppointments_visit(const nlohmann::json& json);
    nlohmann::json AddAppointments(const nlohmann::json& json);
    
    nlohmann::json Get_Today_Appointments(const nlohmann::json& json);
    nlohmann::json Get_Today_Appointments_by_doctor_id(int doctor_id);

    nlohmann::json GetAppointmentsForDoctor(const nlohmann::json& json);
    nlohmann::json GetAppointmentsForPatient(const nlohmann::json& json);
    
    nlohmann::json UpdateAppointmentStatus(const nlohmann::json& json);

private:
    sql::Connection* connection;
public:
};