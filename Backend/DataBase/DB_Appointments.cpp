#include "DB_Appointments.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Appointments::DB_Appointments(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Appointments::AddAppointments_visit(const nlohmann::json& json){
        std::cout << "AddAppointments_visit in DB_Appointments called \n";

        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (json.empty()) 
        {
            throw std::invalid_argument("Missing AddAppointments_visit request."); 
        }

        int doctor_id = json["doctor_id"];
        int patient_id = json["patient_id"];
        std::string price = json["price"];
        std::string duration = json["duration"];
        std::string date = json["date"];
        std::string status = json["status"];


        try {
            //AddAppointments 
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO Appointments (doctor_id, patient_id, price, duration, date, status) 
                VALUES (?, ?, ?, ?, ?, ?)            
            )"));

            pstmt->setInt(1, doctor_id);
            pstmt->setInt(2, patient_id); 
            pstmt->setString(3, price);
            pstmt->setString(4, duration);
            pstmt->setString(5, date);
            pstmt->setString(6, status);

            // Выполнение запроса
            pstmt->executeUpdate();

            answerJson["status"] = "success";
            answerJson["message"] = "AddAppointments_visit saved successfully.";
        } catch (const sql::SQLException &e) {
            std::cerr << "SQL Error: " << e.what() << std::endl;
            answerJson["status"] = "error";
            answerJson["message"] = "Database error occurred.";
        } catch (const std::exception &e) {
            std::cerr << "Error in AddAppointments_visit: " << e.what() << std::endl;
            answerJson["status"] = "error";
            answerJson["message"] = "An error occurred while saving the AddAppointments_visit.";
        }
    std::cout << answerJson.dump(4);

    return answerJson;
}


bool DB_Appointments::AddAppointments(const nlohmann::json& json) {
        std::cout << "AddAppointments in DB_Appointments called \n";

    try {
        int doctor_id = json.at("doctor_id").get<int>();
        int patient_id = json.at("patient_id").get<int>();
        std::string start_date = json.at("start_date").get<std::string>();
        std::string time = json.at("time").get<std::string>();
        std::string status = json.value("status", "Запланирован");
        std::string notes = json.value("notes", ""); // Поле для заметок

        bool has_procedure = json.contains("procedure_id") && !json["procedure_id"].is_null();
        int procedure_id = has_procedure ? json.at("procedure_id").get<int>() : -1;

        Uptr<sql::PreparedStatement> pstmt;

        if (has_procedure) {
            // Проверяем, есть ли процедура в курсе лечения пациента
            pstmt.reset(connection->prepareStatement(R"(
                SELECT COUNT(*) AS count 
                FROM Treatment_Courses 
                WHERE patient_id = ? AND procedure_id = ?
            )"));
            pstmt->setInt(1, patient_id);
            pstmt->setInt(2, procedure_id);
            Uptr<sql::ResultSet> res(pstmt->executeQuery());
            res->next();

            if (res->getInt("count") == 0) {
                std::cerr << "Error: Procedure not found in the patient's course!\n";
                return false;
            }
        }

        // Добавляем прием в таблицу Appointments
        pstmt.reset(connection->prepareStatement(R"(
            INSERT INTO Appointments (doctor_id, patient_id, start_date, time, status, notes) 
            VALUES (?, ?, ?, ?, ?, ?)
        )"));
        pstmt->setInt(1, doctor_id);
        pstmt->setInt(2, patient_id);
        pstmt->setString(3, start_date);
        pstmt->setString(4, time);
        pstmt->setString(5, status);
        pstmt->setString(6, notes);
        pstmt->executeUpdate();

        // Получаем ID созданного приема
        Uptr<sql::PreparedStatement> pstmt_get_id(connection->prepareStatement(R"(
            SELECT LAST_INSERT_ID() AS appointment_id
        )"));
        Uptr<sql::ResultSet> res_id(pstmt_get_id->executeQuery());
        res_id->next();
        int appointment_id = res_id->getInt("appointment_id");

        if (has_procedure) {
            // Связываем процедуру с приемом в таблице Procedures_Appointments
            Uptr<sql::PreparedStatement> pstmt_proc(connection->prepareStatement(R"(
                INSERT INTO Procedures_Appointments (appointment_id, procedures_id) 
                VALUES (?, ?)
            )"));
            pstmt_proc->setInt(1, appointment_id);
            pstmt_proc->setInt(2, procedure_id);
            pstmt_proc->executeUpdate();
        }

        std::cout << "Appointment added successfully!\n";
        return true;

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in AddAppointments: " << e.what() << std::endl;
        return false;
    } catch (nlohmann::json::exception& e) {
        std::cerr << "JSON Error in AddAppointments: " << e.what() << std::endl;
        return false;
    }
}



nlohmann::json DB_Appointments::Get_Today_Appointments(const nlohmann::json& json, int doctor_id) {
    std::cout << "Get_Today_Appointments in DB_Appointments DB called \n";

    nlohmann::json Appointments = nlohmann::json::array(); // Итоговый JSON-массив

    try {
        // SQL-запрос с JOIN
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT a.id AS appointment_id, a.patient_id, a.status, a.time,
                   p.FirstName, p.LastName, p.MiddleName, p.DateOfBirth, 
                   p.Address, p.Phone, p.Email, p.Occupation,
                   p.ConsentToDataProcessing, p.ConsentToSMS, p.FillDate,
                   pr.name AS procedure_name, pr.price AS procedure_price,
                   f.amount AS income, f.date_paid AS finance_date
            FROM Appointments a
            JOIN Patients p ON a.patient_id = p.id
            LEFT JOIN Procedures_Appoitments pa ON a.id = pa.appointment_id
            LEFT JOIN Procedure pr ON pa.procedures_id = pr.id
            LEFT JOIN Finances f ON f.course_id = (SELECT course_id FROM Procedure WHERE id = pa.procedures_id)
            WHERE a.doctor_id = ? AND DATE(a.date) = CURDATE()
        )"));
        pstmt->setInt(1, doctor_id);
        Uptr<sql::ResultSet> res(pstmt->executeQuery());

        while (res->next()) {
            nlohmann::json Appointment;

            // Заполняем данные приёма
            Appointment["appointment_id"] = res->getInt("appointment_id");
            Appointment["status"] = res->getString("status");
            Appointment["appointment_time"] = res->getString("time");

            // Заполняем данные пациента
            nlohmann::json patient_info;
            patient_info["FirstName"] = res->getString("FirstName");
            patient_info["LastName"] = res->getString("LastName");
            patient_info["MiddleName"] = res->getString("MiddleName");
            patient_info["DateOfBirth"] = res->getString("DateOfBirth");
            patient_info["Address"] = res->getString("Address");
            patient_info["Phone"] = res->getString("Phone");
            patient_info["Email"] = res->getString("Email");
            patient_info["Occupation"] = res->getString("Occupation");
            patient_info["ConsentToDataProcessing"] = res->getBoolean("ConsentToDataProcessing");
            patient_info["ConsentToSMS"] = res->getBoolean("ConsentToSMS");
            patient_info["FillDate"] = res->getString("FillDate");
            Appointment["patient_info"] = patient_info;

            // Заполняем данные процедуры (если есть)
            if (res->isNull("procedure_name")) {
                Appointment["procedure_name"] = "Нет процедуры";
                Appointment["procedure_price"] = 0.0;
            } else {
                Appointment["procedure_name"] = res->getString("procedure_name");
                Appointment["procedure_price"] = res->getDouble("procedure_price");
            }

            // Заполняем финансовые данные (если есть)
            if (res->isNull("income")) {
                Appointment["income"] = 0.0;
                Appointment["finance_date"] = "Нет данных";
            } else {
                Appointment["income"] = res->getDouble("income");
                Appointment["finance_date"] = res->getString("finance_date");
            }

            // Добавляем приём в JSON-список
            Appointments.push_back(Appointment);
        }

        if (Appointments.empty()) {
            return {{"message", "No Appointments found for this doctor."}};
        }

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Get_Today_Appointments: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    return Appointments;
}


nlohmann::json DB_Appointments::UpdateAppointmentStatus(const nlohmann::json& json) {
        std::cout << "UpdateAppointmentStatus in DB_Appointments DB called \n";

    try {
        int appointment_id = json["appointment_id"];
        const std::string status = json["status"];
        auto pstmt = connection->prepareStatement(R"(
            UPDATE Appointments SET status = ? WHERE id = ?
        )");
        pstmt->setString(1, status);
        pstmt->setInt(2, appointment_id);
        pstmt->executeUpdate();

        return {{"success", true}, {"message", "Appointment status updated"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

nlohmann::json DB_Appointments::GetAppointmentsForDoctor(const nlohmann::json& json) {
        std::cout << "GetAppointmentsForDoctor in DB_Appointments DB called \n";

        try {
            int doctor_id = json["doctor_id"];
            auto pstmt = connection->prepareStatement(R"(
                SELECT * FROM Appointments WHERE doctor_id = ?
            )");
            pstmt->setInt(1, doctor_id);
            auto res = pstmt->executeQuery();

            nlohmann::json appointments = nlohmann::json::array();
            while (res->next()) {
                nlohmann::json appointment;
                appointment["id"] = res->getInt("id");
                appointment["patient_id"] = res->getInt("patient_id");
                appointment["start_date"] = res->getString("start_date");
                appointment["time"] = res->getString("time");
                appointment["status"] = res->getString("status");
                appointment["notes"] = res->getString("notes");
                appointments.push_back(appointment);
            }

            return {{"success", true}, {"appointments", appointments}};
        } catch (const sql::SQLException& e) {
            return {{"error", "Database error: " + std::string(e.what())}};
        }
    }

nlohmann::json DB_Appointments::GetAppointmentsForPatient(const nlohmann::json& json) {
        std::cout << "GetAppointmentsForPatient in DB_Appointments DB called \n";

        try {
            int patient_id = json["patient_id"];

            auto pstmt = connection->prepareStatement(R"(
                SELECT * FROM Appointments WHERE patient_id = ?
            )");
            pstmt->setInt(1, patient_id);
            auto res = pstmt->executeQuery();

            nlohmann::json appointments = nlohmann::json::array();
            while (res->next()) {
                nlohmann::json appointment;
                appointment["id"] = res->getInt("id");
                appointment["doctor_id"] = res->getInt("doctor_id");
                appointment["start_date"] = res->getString("start_date");
                appointment["time"] = res->getString("time");
                appointment["status"] = res->getString("status");
                appointment["notes"] = res->getString("notes");
                appointments.push_back(appointment);
            }

            return {{"success", true}, {"appointments", appointments}};
        } catch (const sql::SQLException& e) {
            return {{"error", "Database error: " + std::string(e.what())}};
        }
    }