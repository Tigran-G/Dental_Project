#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <nlohmann/json.hpp>
#include <cppconn/prepared_statement.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include "DB_Course.hpp"
template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Course::DB_Course(sql::Connection* conn):connection(conn){};

nlohmann::json DB_Course::AddCourse(const nlohmann::json& requestData) {
        std::cout << " AddCourse in DB_Course called \n";

        try {
            int patient_id = requestData["patient_id"];
            int doctor_id = requestData["doctor_id"];
            std::string start_date = requestData["start_date"];
            std::string end_date = requestData["end_date"];
            std::string status = "Запланирован";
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
        // Возвращаем ошибку базы данных в случае возникновения исключения
            return {{"error", "Ошибка базы данных: " + std::string(e.what())}};
        } catch (const std::exception& e) {
            // Обработка других неожиданных ошибок
            return {{"error", "Неожиданная ошибка: " + std::string(e.what())}};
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
    std::cout << "Procedures_Appointments in DB_Course called \n";
    std::cout << "procedure_id = " << procedure_id << " appointment_id = " << appointment_id << "\n";
    try {
        // Проверка наличия procedure_id в таблице Procedures
        auto procedure_check = connection->prepareStatement(R"(
            SELECT COUNT(*) FROM Procedures WHERE id = ?
        )");
        procedure_check->setInt(1, procedure_id);
        std::unique_ptr<sql::ResultSet> res_procedure(procedure_check->executeQuery());

        if (res_procedure->next() && res_procedure->getInt(1) == 0) {
            return {{"error", "Неверный procedure_id: " + std::to_string(procedure_id)}};
        }

        // Проверка наличия appointment_id в таблице Appointments
        auto appointment_check = connection->prepareStatement(R"(
            SELECT COUNT(*) FROM Appointments WHERE id = ?
        )");
        appointment_check->setInt(1, appointment_id);
        std::unique_ptr<sql::ResultSet> res_appointment(appointment_check->executeQuery());

        if (res_appointment->next() && res_appointment->getInt(1) == 0) {
            return {{"error", "Неверный appointment_id: " + std::to_string(appointment_id)}};
        }

        // Если procedure_id и appointment_id существуют, вставляем запись в Procedures_Appointments
        auto pstmt = connection->prepareStatement(R"(
            INSERT INTO Procedures_Appointments (procedure_id, appointment_id) 
            VALUES (?, ?)
        )");

        pstmt->setInt(1, procedure_id);
        pstmt->setInt(2, appointment_id);
        pstmt->executeUpdate();
        std::cout << "Procedures_Appointments in DB_Course Ended \n";

        return {{"success", true}, {"message", "Запись добавлена успешно"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Ошибка базы данных: " + std::string(e.what())}};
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

nlohmann::json DB_Course::GetActiveCoursePatient(int patient_id) {
    try {
        // 1. Проверяем, есть ли у пациента активный курс
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT id FROM Courses WHERE patient_id = ? AND status = 'В процессе'
        )"));
        pstmt->setInt(1, patient_id);
        Uptr<sql::ResultSet> res(pstmt->executeQuery());

        if (!res->next()) {
            return {{"course_id", nullptr}, {"procedures", nlohmann::json::array()}};
        }

        int course_id = res->getInt("id");

        // 2. Получаем процедуры, связанные с этим курсом
        Uptr<sql::PreparedStatement> pstmtProc(connection->prepareStatement(R"(
            SELECT p.id, pt.name, p.status, p.date
            FROM Procedures p
            JOIN ProcedureTypes pt ON p.procedure_type_id = pt.id
            WHERE p.course_id = ?
        )"));
        pstmtProc->setInt(1, course_id);
        Uptr<sql::ResultSet> resProc(pstmtProc->executeQuery());

        nlohmann::json procedures = nlohmann::json::array();
        while (resProc->next()) {
            nlohmann::json procedure;
            procedure["id"] = resProc->getInt("id");
            procedure["name"] = resProc->getString("name");
            procedure["status"] = resProc->getString("status");
            procedure["date"] = resProc->getString("date");
            procedures.push_back(procedure);
        }

        return {{"course_id", course_id}, {"procedures", procedures}};
    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in GetActiveCoursePatient: " << e.what() << std::endl;
        return {{"error", "Ошибка базы данных"}};
    }
}
