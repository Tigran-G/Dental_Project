#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <nlohmann/json.hpp>
#include <cppconn/prepared_statement.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include "DB_Course.hpp"


DB_Course::DB_Course(sql::Connection* conn):connection(conn){};

nlohmann::json DB_Course::AddCourse(const nlohmann::json& requestData) {
        std::cout << " AddCourse in DB_Course called \n";

        try {
            int patient_id = requestData["patient_id"];
            int doctor_id = requestData["doctor_id"];
            std::string start_date = requestData["start_date"];
            std::string end_date = requestData["end_date"];
            std::string status = requestData["status"];
            std::string notes = requestData["notes"];

            auto pstmt = connection->prepareStatement(R"(
                INSERT INTO Courses (patient_id, doctor_id, start_date, end_date, status, notes)
                VALUES (?, ?, ?, ?, ?, ?)
            )");
            pstmt->setInt(1, patient_id);
            pstmt->setInt(2, doctor_id);
            pstmt->setString(3, start_date);
            pstmt->setString(4, end_date);
            pstmt->setString(5, status);
            pstmt->setString(6, notes);
            pstmt->executeUpdate();

            std::unique_ptr<sql::Statement> stmt(connection->createStatement());
                std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT LAST_INSERT_ID();"));

                int course_id = -1;
                if (res->next()) {
                    course_id = res->getInt(1);
                }
            
            return {{"success", true}, {"message", "Course added successfully"}, {"course_id", course_id}};
        } catch (const sql::SQLException& e) {
            return {{"error", "Database error: " + std::string(e.what())}};
        }
}


nlohmann::json DB_Course::AssignProceduresToCourse(const nlohmann::json& requestData) {
            std::cout << " AssignProceduresToCourse in DB_Course called \n";

        try {
            int course_id = requestData["course_id"];
            std::vector<int> procedure_ids = requestData["procedure_ids"];

            auto pstmt = connection->prepareStatement(R"(
                INSERT INTO Procedure (course_id, procedure_type_id, patient_id, status)
                VALUES (?, ?, ?, 'Назначено')
            )");

            for (int procedure_id : procedure_ids) {
                pstmt->setInt(1, course_id);
                pstmt->setInt(2, procedure_id);
                pstmt->setInt(3, requestData["patient_id"]);
                pstmt->executeUpdate();
            }

            return {{"success", true}, {"message", "Procedures assigned to course"}};
        } catch (const sql::SQLException& e) {
            return {{"error", "Database error: " + std::string(e.what())}};
        }
}

nlohmann::json DB_Course::Procedures_Appointments(int procedure_id, int appointment_id) {
            std::cout << " Procedures_Appointments in DB_Course called \n";

        try {

            auto pstmt = connection->prepareStatement(R"(
                INSERT INTO Procedures_Appointments (procedure_id, appointment_id) 
                VALUES (?, ?)
            )");

                pstmt->setInt(1, procedure_id);
                pstmt->setInt(2, appointment_id);
                pstmt->executeUpdate();
            

            return {{"success", true}, {"message", "Procedures_Appointments"}};
        } catch (const sql::SQLException& e) {
            return {{"error", "Database error: " + std::string(e.what())}};
        }
}



nlohmann::json DB_Course::GetCourseDetails(const nlohmann::json& json) {
            std::cout << " GetCourseDetails in DB_Course called \n";

    try {
        int course_id = json["course_id"];
        auto pstmt = connection->prepareStatement(R"(
            SELECT * FROM Courses WHERE id = ?
        )");
        pstmt->setInt(1, course_id);
        auto res = pstmt->executeQuery();

        if (res->next()) {
            nlohmann::json course;
            course["id"] = res->getInt("id");
            course["patient_id"] = res->getInt("patient_id");
            course["doctor_id"] = res->getInt("doctor_id");
            course["start_date"] = res->getString("start_date");
            course["end_date"] = res->getString("end_date");
            course["status"] = res->getString("status");
            course["notes"] = res->getString("notes");
            return {{"success", true}, {"course_details", course}};
        } else {
            return {{"error", "Course not found"}};
        }
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}