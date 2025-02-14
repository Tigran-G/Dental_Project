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


// Function to convert "DD.MM.YYYY" to "YYYY-MM-DD"
std::string ConvertToMySQLDateFormat(const std::string& date) {
    std::istringstream iss(date);
    std::tm tm = {};
    
    // Парсим "DD.MM.YYYY"
    iss >> std::get_time(&tm, "%d.%m.%Y");
    if (iss.fail()) {
        throw std::invalid_argument("Invalid date format: " + date);
    }

    // Преобразуем в "YYYY-MM-DD"
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}


// Function to add an appointment
nlohmann::json DB_Appointments::AddAppointments(const nlohmann::json& json) {
    std::cout << "AddAppointments in DB_Appointments called \n";
    std::cout << json.dump(4);

    // Validate input
    if (json.empty()) {
        return {{"error", "Missing AddAppointments request."}};
    }

    try {
        // Extract and convert datetime
        std::string datetime = json.at("datetime");  // Throws if missing
        size_t spacePos = datetime.find(" ");
        if (spacePos == std::string::npos) {
            return {{"error", "Invalid datetime format!"}};
        }
        
        std::string date = datetime.substr(0, spacePos);
        std::string time = datetime.substr(spacePos + 1);

        // Convert date format to MySQL standard (YYYY-MM-DD)
        std::string formattedDate = ConvertToMySQLDateFormat(date);

        std::cout << "Formatted Date: " << formattedDate << std::endl;
        std::cout << "Time: " << time << std::endl;

        // Extract other fields
        int doctor_id = json.at("doctor_id");
        int patient_id = json.at("patient_id");
        //int procedure_id = json.value("procedure_id", 0);  // Default 0 if missing
        std::string status = "Запланирован";
        std::string notes = json.value("notes", "");

        // Prepare and execute the SQL INSERT query
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            INSERT INTO Appointments (patient_id, doctor_id, date, time, status, notes) 
            VALUES (?, ?, ?, ?, ?, ?)
        )"));

        pstmt->setInt(1, patient_id);
        pstmt->setInt(2, doctor_id);
        pstmt->setString(3, formattedDate);
        pstmt->setString(4, time);
        pstmt->setString(5, status);
        pstmt->setString(6, notes);

        // Execute query
        int rowsAffected = pstmt->executeUpdate();
        if (rowsAffected == 0) {
            return {{"error", "Appointment was not added. No rows affected."}};
        }

        // Retrieve last inserted ID
        std::unique_ptr<sql::Statement> stmt(connection->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT LAST_INSERT_ID();"));

        int appointment_id = -1;
        if (res->next()) {
            appointment_id = res->getInt(1);
        }

        std::cout << "Appointment ID: " << appointment_id << std::endl;

        // Return success response
        return {{"success", true}, {"message", "Appointment added successfully"}, {"appointment_id", appointment_id}};

    } catch (const sql::SQLException& e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}




nlohmann::json DB_Appointments::Get_Today_Appointments_by_doctor_id(int doctor_id) {
    std::cout << "Get_Today_Appointments_by_doctor_id in DB_Appointments DB called \n";

    nlohmann::json Appointments = nlohmann::json::array(); // Итоговый JSON-массив

    try {
        // SQL-запрос с JOIN
       Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT a.id AS appointment_id, a.patient_id, a.status, a.time,
                p.first_name, p.last_name, p.middle_name, p.date_of_birth, 
                p.address, p.phone, p.email, p.occupation,
                p.consent_data_processing, p.consent_sms, p.created_at,
                pt.name AS procedure_name, pr.current_price AS procedure_price,
                f.amount AS income, f.date_paid AS finance_date
            FROM Appointments a
            JOIN Patients p ON a.patient_id = p.id
            LEFT JOIN Procedures_Appointments pa ON a.id = pa.appointment_id
            LEFT JOIN Procedures pr ON pa.procedure_id = pr.id
            LEFT JOIN ProcedureTypes pt ON pr.procedure_type_id = pt.id
            LEFT JOIN Finances f ON f.course_id = (SELECT course_id FROM Procedures WHERE id = pa.procedure_id)
            WHERE a.doctor_id = ? AND a.date >= CURDATE() AND a.date < CURDATE() + INTERVAL 1 DAY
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

nlohmann::json DB_Appointments::Get_Today_Appointments(const nlohmann::json& json) {
    std::cout << "Get_Today_Appointments in DB_Appointments DB called \n";

    nlohmann::json Appointments = nlohmann::json::array(); // Итоговый JSON-массив

    try {
        // SQL-запрос с JOIN для получения всех приёмов для всех врачей
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT a.id AS appointment_id, a.doctor_id, a.patient_id, a.status, a.time,
                p.first_name, p.last_name, p.middle_name, p.date_of_birth, 
                p.address, p.phone, p.email, p.occupation,
                p.consent_data_processing, p.consent_sms, p.created_at,
                pt.name AS procedure_name, pr.current_price AS procedure_price,
                f.amount AS income, f.date_paid AS finance_date,
                d.first_name AS doctor_name, d.last_name AS doctor_surname
            FROM Appointments a
            JOIN Patients p ON a.patient_id = p.id
            LEFT JOIN Procedures_Appointments pa ON a.id = pa.appointment_id
            LEFT JOIN Procedures pr ON pa.procedure_id = pr.id
            LEFT JOIN ProcedureTypes pt ON pr.procedure_type_id = pt.id
            LEFT JOIN Finances f ON f.course_id = (SELECT course_id FROM Procedures WHERE id = pa.procedure_id)
            JOIN Doctors d ON a.doctor_id = d.id
            WHERE a.date >= CURDATE() AND a.date < CURDATE() + INTERVAL 1 DAY
        )"));

        Uptr<sql::ResultSet> res(pstmt->executeQuery());

        while (res->next()) {
            nlohmann::json Appointment;

            // Заполняем данные приёма
            Appointment["appointment_id"] = res->getInt("appointment_id");
            Appointment["doctor_id"] = res->getInt("doctor_id");
            Appointment["doctor_name"] = res->getString("doctor_name");  // Имя доктора
            Appointment["status"] = res->getString("status");
            Appointment["appointment_time"] = res->getString("time");

            // Заполняем данные пациента
            nlohmann::json patient_info;
            patient_info["FirstName"] = res->getString("first_name");
            patient_info["LastName"] = res->getString("last_name");
            patient_info["MiddleName"] = res->getString("middle_name");
            patient_info["DateOfBirth"] = res->getString("date_of_birth");
            patient_info["Address"] = res->getString("address");
            patient_info["Phone"] = res->getString("phone");
            patient_info["Email"] = res->getString("email");
            patient_info["Occupation"] = res->getString("occupation");
            patient_info["ConsentToDataProcessing"] = res->getBoolean("consent_data_processing");
            patient_info["ConsentToSMS"] = res->getBoolean("consent_sms");
            patient_info["FillDate"] = res->getString("created_at");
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
            return {{"message", "No Appointments found for today."}};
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
                SELECT * FROM Appointments WHERE doctor_id = ? ORDER BY date DESC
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
                SELECT * FROM Appointments WHERE patient_id = ? ORDER BY date DESC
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

    