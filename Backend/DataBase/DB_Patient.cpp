#include "DB_Patient.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Patient::DB_Patient(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Patient::Create_Patient(const nlohmann::json& json){
        std::cout << "Create_Patient in DB  called \n";

        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (json.empty()) 
        {
            throw std::invalid_argument("Missing Create_Patient request.");
        }

        std::string FirstName = json["FirstName"];
        std::string LastName = json["LastName"];
        std::string MiddleName = json["MiddleName"];
        std::string DateOfBirth = json["DateOfBirth"];
        std::string Address = json["Address"];
        std::string Phone = json["Phone"];
        std::string Email = json["Email"];
        std::string Occupation = json["Occupation"];
        bool ConsentToDataProcessing = json["ConsentToDataProcessing"];
        bool ConsentToSMS = json["ConsentToSMS"];
        std::string FillDate = json["FillDate"];


        try {
            //Create_user 
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO Patients (FirstName, LastName, MiddleName, DateOfBirth, Address, Phone,
                Email, Occupation, ConsentToDataProcessing, ConsentToSMS, FillDate) 
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)            
            )"));

            pstmt->setString(1, FirstName);
            pstmt->setString(2, LastName);
            pstmt->setString(3, MiddleName);
            pstmt->setString(4, DateOfBirth);
            pstmt->setString(5, Address);
            pstmt->setString(6, Phone); 
            pstmt->setString(7, Email); 
            pstmt->setString(8, Occupation); 
            pstmt->setBoolean(9, ConsentToDataProcessing); 
            pstmt->setBoolean(10, ConsentToSMS); 
            pstmt->setString(11, FillDate);

            // Выполнение запроса
            pstmt->executeUpdate();

            answerJson["status"] = "success";
            answerJson["message"] = "Document saved successfully.";
        } catch (const sql::SQLException &e) {
            std::cerr << "SQL Error: " << e.what() << std::endl;
            answerJson["status"] = "error";
            answerJson["message"] = "Database error occurred.";
        } catch (const std::exception &e) {
            std::cerr << "Error in SaveDocumentInfo: " << e.what() << std::endl;
            answerJson["status"] = "error";
            answerJson["message"] = "An error occurred while saving the document.";
        }
    std::cout << answerJson.dump(4);

    return answerJson;
}

//FirstName, LastName, MiddleName, DateOfBirth, Address, Phone,
//Email, Occupation, ConsentToDataProcessing, ConsentToSMS, FillDate

// Petqa popoxvi
nlohmann::json DB_Patient::Show_Today_Patient(const nlohmann::json& json, int doctor_id) {
    std::cout << " Show_Today_Patient DB called \n";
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
            patient["FirstName"] = res->getString("FirstName");
            patient["LastName"] = res->getString("LastName");
            patient["MiddleName"] = res->getString("MiddleName");
            patient["DateOfBirth"] = res->getString("DateOfBirth");
            patient["Address"] = res->getString("Address");
            patient["Phone"] = res->getString("Phone");
            patient["Email"] = res->getString("Email");
            patient["Occupation"] = res->getString("Occupation");
            patient["ConsentToDataProcessing"] = res->getBoolean("ConsentToDataProcessing");
            patient["ConsentToSMS"] = res->getBoolean("ConsentToSMS");
            patient["FillDate"] = res->getString("FillDate");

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
    std::cout << " Get_All_Patient_info DB called \n";

    int patient_id = json["patient_id"];
    
    nlohmann::json patient = nlohmann::json::array(); // Создаем JSON-массив для всех пациентов

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT * FROM Patients WHERE id = ?
        )"));
        pstmt->setInt(1, patient_id);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
            patient["id"] = patient_id;
            patient["FirstName"] = res->getString("FirstName");
            patient["LastName"] = res->getString("LastName");
            patient["MiddleName"] = res->getString("MiddleName");
            patient["DateOfBirth"] = res->getString("DateOfBirth");
            patient["Address"] = res->getString("Address");
            patient["Phone"] = res->getString("Phone");
            patient["Email"] = res->getString("Email");
            patient["Occupation"] = res->getString("Occupation");
            patient["ConsentToDataProcessing"] = res->getBoolean("ConsentToDataProcessing");
            patient["ConsentToSMS"] = res->getBoolean("ConsentToSMS");
            patient["FillDate"] = res->getString("FillDate");

        if (patient.empty()) {
            return {{"message", "No patients found for this doctor."}};
        }

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Show_Today_Patient: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    return patient;
}

nlohmann::json DB_Patient::GetPatientCourses(const nlohmann::json& json) {
    std::cout << " GetPatientCourses in DB_Patient called \n";

    int patient_id = json["patient_id"];

    try {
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
        std::string query = "SELECT id, FirstName, LastName, MiddleName, Phone FROM Patients WHERE 1=1";
        
        if (json.contains("FirstName") && !json["FirstName"].get<std::string>().empty()) {
            query += " AND FirstName LIKE ?";
        }
        if (json.contains("LastName") && !json["LastName"].get<std::string>().empty()) {
            query += " AND LastName LIKE ?";
        }
        if (json.contains("MiddleName") && !json["MiddleName"].get<std::string>().empty()) {
            query += " AND MiddleName LIKE ?";
        }
        if (json.contains("Phone") && !json["Phone"].get<std::string>().empty()) {
            query += " AND Phone LIKE ?";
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
            patient["FirstName"] = res->getString("FirstName");
            patient["LastName"] = res->getString("LastName");
            patient["MiddleName"] = res->getString("MiddleName");
            patient["Phone"] = res->getString("Phone");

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
