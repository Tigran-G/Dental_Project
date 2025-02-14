#include "DB_Patient.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Patient::DB_Patient(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Patient::Create_Patient(const nlohmann::json& json) {
    std::cout << "Create_Patient in DB called\n";
    std::cout << json.dump(4);
    nlohmann::json answerJson;

    if (json.empty()) {
        throw std::invalid_argument("Missing Create_Patient request.");
    }

    std::string first_name = json["FirstName"];
    std::string last_name = json["LastName"];
    std::string middle_name = json["MiddleName"];
    std::string date_of_birth = json["DateOfBirth"];
    std::string gender = json["Gender"];
    std::string address = json["Address"];
    std::string phone = json["Phone"];
    std::string email = json["Email"];
    std::string occupation = json["Occupation"];
    bool consent_data_processing = json["ConsentToDataProcessing"];
    bool consent_sms = json["ConsentToSMS"];

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            INSERT INTO Patients (first_name, last_name, middle_name, date_of_birth, gender, 
                                  address, phone, email, occupation, consent_data_processing, consent_sms) 
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)            
        )"));

        pstmt->setString(1, first_name);
        pstmt->setString(2, last_name);
        pstmt->setString(3, middle_name);
        pstmt->setString(4, date_of_birth);
        pstmt->setString(5, gender);
        pstmt->setString(6, address);
        pstmt->setString(7, phone);
        pstmt->setString(8, email);
        pstmt->setString(9, occupation);
        pstmt->setInt(10, consent_data_processing ? 1 : 0);
        pstmt->setInt(11, consent_sms ? 1 : 0);

        pstmt->executeUpdate();

        answerJson["status"] = "success";
        answerJson["message"] = "Patient saved successfully.";
    } catch (const sql::SQLException &e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        answerJson["status"] = "error";
        answerJson["message"] = "Database error occurred.";
    } catch (const std::exception &e) {
        std::cerr << "Error in Create_Patient: " << e.what() << std::endl;
        answerJson["status"] = "error";
        answerJson["message"] = "An error occurred while saving the patient.";
    }

    std::cout << answerJson.dump(4);
    return answerJson;
}


//FirstName, LastName, MiddleName, DateOfBirth, Address, Phone,
//Email, Occupation, ConsentToDataProcessing, ConsentToSMS, FillDate

// Petqa popoxvi
nlohmann::json DB_Patient::Show_Today_Patient(const nlohmann::json& json) {
    std::cout << "Show_Today_Patient DB called\n";
    nlohmann::json patients = nlohmann::json::array();

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT id, first_name, last_name, middle_name, date_of_birth, gender, 
                   address, phone, email, occupation, consent_data_processing, consent_sms, created_at 
            FROM Patients
        )"));

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        while (res->next()) {
            nlohmann::json patient;
            patient["id"] = res->getInt("id");
            patient["FirstName"] = res->getString("first_name");
            patient["LastName"] = res->getString("last_name");
            patient["MiddleName"] = res->getString("middle_name");
            patient["DateOfBirth"] = res->getString("date_of_birth");
            patient["Gender"] = res->getString("gender");
            patient["Address"] = res->getString("address");
            patient["Phone"] = res->getString("phone");
            patient["Email"] = res->getString("email");
            patient["Occupation"] = res->getString("occupation");
            patient["ConsentToDataProcessing"] = res->getInt("consent_data_processing");
            patient["ConsentToSMS"] = res->getInt("consent_sms");
            patient["CreatedAt"] = res->getString("created_at");

            patients.push_back(patient);
        }

        if (patients.empty()) {
            return {{"message", "No patients found."}};
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Show_Today_Patient: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    return patients;
}

nlohmann::json DB_Patient::Show_Today_Patient_by_doctor_id(const nlohmann::json& json, int doctor_id) {
    std::cout << " Show_Today_Patient_by_doctor_id DB called \n";
    nlohmann::json patients = nlohmann::json::array(); // Создаем JSON-массив для всех пациентов

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT * FROM Patients WHERE doctor_id = ?
        )"));
        pstmt->setInt(1, doctor_id);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        while (res->next()) { // Итерируем по всем записям
            nlohmann::json patient;
            patient["id"] = res->getInt("id");
            patient["FirstName"] = res->getString("first_name");
            patient["LastName"] = res->getString("last_name");
            patient["MiddleName"] = res->getString("middle_name");
            patient["DateOfBirth"] = res->getString("date_of_birth");
            patient["Gender"] = res->getString("gender");
            patient["Address"] = res->getString("address");
            patient["Phone"] = res->getString("phone");
            patient["Email"] = res->getString("email");
            patient["Occupation"] = res->getString("occupation");
            patient["ConsentToDataProcessing"] = res->getInt("consent_data_processing");
            patient["ConsentToSMS"] = res->getInt("consent_sms");
            patient["CreatedAt"] = res->getString("created_at");

            patients.push_back(patient); // Добавляем пациента в массив
        }

        if (patients.empty()) {
            return {{"message", "No patients found for this doctor."}};
        }

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Show_Today_Patient: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    return patients;
}



nlohmann::json DB_Patient::Get_All_Patient_info(const nlohmann::json& json) {
    std::cout << "Get_All_Patient_info DB called\n";

    int patient_id = json["patient_id"];

    nlohmann::json patient; // Должен быть объект, а не массив

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT * FROM Patients WHERE id = ?
        )"));
        pstmt->setInt(1, patient_id);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());

        if (!res->next()) {  // Проверяем, есть ли данные
            return {{"message", "No patients found for this ID."}};
        }

        patient["id"] = patient_id;
        patient["FirstName"] = res->getString("first_name");
        patient["LastName"] = res->getString("last_name");
        patient["MiddleName"] = res->getString("middle_name");
        patient["DateOfBirth"] = res->getString("date_of_birth");
        patient["Gender"] = res->getString("gender");
        patient["Address"] = res->getString("address");
        patient["Phone"] = res->getString("phone");
        patient["Email"] = res->getString("email");
        patient["Occupation"] = res->getString("occupation");
        patient["ConsentToDataProcessing"] = res->getInt("consent_data_processing");
        patient["ConsentToSMS"] = res->getInt("consent_sms");
        patient["CreatedAt"] = res->getString("created_at");

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Get_All_Patient_info: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    return patient;
}


nlohmann::json DB_Patient::GetPatientCourses(const nlohmann::json& json) {
    std::cout << " GetPatientCourses in DB_Patient called \n";


    try {
        int patient_id = json["patient_id"];
        
        auto pstmt = connection->prepareStatement(R"(
            SELECT * FROM Courses WHERE patient_id = ?
        )");
        pstmt->setInt(1, patient_id);
        auto res = pstmt->executeQuery();

        nlohmann::json courses = nlohmann::json::array();
        while (res->next()) {
            nlohmann::json course;
            course["id"] = res->getInt("id");
            course["doctor_id"] = res->getInt("doctor_id");
            course["start_date"] = res->getString("start_date");
            course["end_date"] = res->getString("end_date");
            course["status"] = res->getString("status");
            course["notes"] = res->getString("notes");
            courses.push_back(course);
        }

        return {{"success", true}, {"courses", courses}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}


nlohmann::json DB_Patient::Search_Patient(const nlohmann::json& json) {
    std::cout << "Search_Patient in DB_Patient called\n";
    
    nlohmann::json patients = nlohmann::json::array();  // Массив для пациентов

    try {
        std::string query = "SELECT id, first_name, last_name, middle_name, phone FROM Patients WHERE 1=1";
        
        if (json.contains("FirstName") && !json["FirstName"].get<std::string>().empty()) {
            query += " AND first_name LIKE ?";
        }
        if (json.contains("LastName") && !json["LastName"].get<std::string>().empty()) {
            query += " AND last_name LIKE ?";
        }
        if (json.contains("MiddleName") && !json["MiddleName"].get<std::string>().empty()) {
            query += " AND middle_name LIKE ?";
        }
        if (json.contains("Phone") && !json["Phone"].get<std::string>().empty()) {
            query += " AND phone LIKE ?";
        }

        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));
        int paramIndex = 1;
        
        if (json.contains("FirstName") && !json["FirstName"].get<std::string>().empty()) {
            pstmt->setString(paramIndex++, "%" + json["FirstName"].get<std::string>() + "%");
        }
        if (json.contains("LastName") && !json["LastName"].get<std::string>().empty()) {
            pstmt->setString(paramIndex++, "%" + json["LastName"].get<std::string>() + "%");
        }
        if (json.contains("MiddleName") && !json["MiddleName"].get<std::string>().empty()) {
            pstmt->setString(paramIndex++, "%" + json["MiddleName"].get<std::string>() + "%");
        }
        if (json.contains("Phone") && !json["Phone"].get<std::string>().empty()) {
            pstmt->setString(paramIndex++, "%" + json["Phone"].get<std::string>() + "%");
        }

        Uptr<sql::ResultSet> res(pstmt->executeQuery());

        while (res->next()) {
            nlohmann::json patient;
            patient["id"] = res->getInt("id");
            patient["FirstName"] = res->getString("first_name");
            patient["LastName"] = res->getString("last_name");
            patient["MiddleName"] = res->getString("middle_name");
            patient["Phone"] = res->getString("phone");

            patients.push_back(patient);
        }

        if (patients.empty()) {
            return {{"message", "No patients found matching the criteria."}};
        }

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Search_Patient: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    return patients;  // Возвращаем найденных пациентов
}


nlohmann::json DB_Patient::get_patients_count(const nlohmann::json& json) {
    std::cout << "get_patients_count in DB_Patient called\n";

    try {
        auto pstmt = connection->prepareStatement(R"(
            SELECT COUNT(*) FROM Patients
        )");
     
        auto res = pstmt->executeQuery();
        int patient_count = 0;
        
        // Извлекаем количество пациентов
        if (res->next()) {
            patient_count = res->getInt(1);  // Количество будет в первом столбце
        }

        return {{"success", true}, {"patients_count", patient_count}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}


nlohmann::json DB_Patient::get_patients_count_by_doctor_id(int doctor_id) {
    std::cout << "get_patients_count_by_doctor_id in DB_Patient called\n";

    try {
        auto pstmt = connection->prepareStatement(R"(
            SELECT COUNT(*) FROM Patients WHERE doctor_id = ?
        )");
        
        pstmt->setInt(1, doctor_id);
        auto res = pstmt->executeQuery();
        int patient_count = 0;
        
        // Извлекаем количество пациентов
        if (res->next()) {
            patient_count = res->getInt(1);  // Количество будет в первом столбце
        }

        return {{"success", true}, {"patients_count", patient_count}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}