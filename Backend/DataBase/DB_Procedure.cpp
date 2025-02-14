#include "DB_Procedure.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Procedure::DB_Procedure(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Procedure::AddProcedure_type(const nlohmann::json& json){
        std::cout << "AddProcedure_type in DB_Procedure  called \n";

        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (json.empty()) 
        {
            throw std::invalid_argument("Missing Create_Patient request.");
        }

        std::string name = json["name"];
        std::string description = json["description"];
        std::string duration_minutes = json["duration_minutes"];
        std::string price = json["price"];
        std::string category = json["category"];
        std::string created_at = json["created_at"];
       


        try {
            //Create_user 
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO ProcedureTypes (name, description, duration_minutes, price, category, created_at) 
                VALUES (?, ?, ?, ?, ?, ?)            
            )"));

            pstmt->setString(1, name);
            pstmt->setString(2, description);
            pstmt->setString(3, duration_minutes);
            pstmt->setString(4, price);
            pstmt->setString(5, category);
            pstmt->setString(6, created_at);

            // Выполнение запроса
            pstmt->executeUpdate();

            answerJson["status"] = "success";
            answerJson["message"] = "Document saved successfully.";
        } catch (const sql::SQLException &e) {
            std::cerr << "SQL Error: " << e.what() << std::endl;
            answerJson["status"] = "error";
            answerJson["message"] = "Database error occurred.";
        } catch (const std::exception &e) {
            std::cerr << "Error in AddProcedure: " << e.what() << std::endl;
            answerJson["status"] = "error";
            answerJson["message"] = "An error occurred while saving the document.";
        }
    std::cout << answerJson.dump(4);

    return answerJson;
}


nlohmann::json DB_Procedure::GetProcedures_type(const nlohmann::json& json) {
    std::cout << "GetProcedures_type in DB_Procedure called\n";

    nlohmann::json Procedures = nlohmann::json::array();

    // ✅ Проверяем соединение
    if (!connection) {
        std::cerr << "Ошибка: Подключение к БД отсутствует!" << std::endl;
        return {{"error", "Database connection is null"}};
    }

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT id, name, description, duration_minutes, price, category, created_at FROM ProcedureTypes
        )"));

        if (!pstmt) {
            std::cerr << "Ошибка: prepareStatement вернул nullptr!" << std::endl;
            return {{"error", "Failed to prepare statement"}};
        }

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        if (!res) {
            std::cerr << "Ошибка: executeQuery вернул nullptr!" << std::endl;
            return {{"error", "Failed to execute query"}};
        }

        while (res->next()) {
            nlohmann::json Procedure;
            Procedure["id"] = res->getInt("id");
            Procedure["name"] = res->getString("name");
            Procedure["description"] = res->getString("description");
            Procedure["duration_minutes"] = res->getInt("duration_minutes"); // ✅ убрали isNull()
            
            // ✅ Безопасно получаем price как строку и конвертируем
            std::string priceStr = res->getString("price");
            Procedure["price"] = priceStr.empty() ? 0.0 : std::stod(priceStr);

            Procedure["category"] = res->getString("category");
            Procedure["created_at"] = res->getString("created_at");

            Procedures.push_back(Procedure);
        }

        if (Procedures.empty()) {
            return {{"message", "No procedures found."}};
        }

    } catch (const sql::SQLException& e) {
        std::cerr << "SQL Error: " << e.what()
                  << " (SQLState: " << e.getSQLState() 
                  << ", Error Code: " << e.getErrorCode() << ")" << std::endl;
        return {{"error", "Database error occurred."}};
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: исключение std::exception: " << e.what() << std::endl;
        return {{"error", "Unknown error occurred"}};
    } catch (...) {
        std::cerr << "Ошибка: Неизвестное исключение в GetProcedures_type" << std::endl;
        return {{"error", "Unknown fatal error"}};
    }

    std::cout << "Procedure_type answer = " << Procedures.dump(4) << "\n";
    return Procedures;
}



nlohmann::json DB_Procedure::AddProcedure(const nlohmann::json& json) {
    std::cout << "AddProcedure in DB_Procedure called\n";
    std::cout << json.dump(4);
    
    nlohmann::json answerJson;
    
    if (json.empty()) {
        throw std::invalid_argument("Missing AddProcedure request.");
    }

    // Check for required fields in the JSON and handle errors if any are missing
    if (json.find("procedure_type_id") == json.end() || 
        json.find("course_id") == json.end() ||
        json.find("patient_id") == json.end() ||
        json.find("current_price") == json.end() ||
        json.find("start_date") == json.end() ||
        json.find("notes") == json.end() ||
        json.find("tooth_id") == json.end() ||
        json.find("duration_minutes") == json.end()) {
        throw std::invalid_argument("Missing required fields in AddProcedure request.");
    }

    int procedure_type_id = json["procedure_type_id"];
    int course_id = json["course_id"];
    int patient_id = json["patient_id"];
    double current_price = json["current_price"]; // changed to double for DECIMAL type
    std::string date = json["start_date"];
    std::string status = "Назначено";  // Default status
    std::string notes = json["notes"];
    int tooth_id = json["tooth_id"];
    int current_duration_minutes = json["duration_minutes"];

    try {
        // Prepared statement for inserting the procedure
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            INSERT INTO Procedures (procedure_type_id, course_id, patient_id,
                                  current_price, date, status, notes, tooth_id, current_duration_minutes) 
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)            
        )"));

        pstmt->setInt(1, procedure_type_id);
        pstmt->setInt(2, course_id);
        pstmt->setInt(3, patient_id);
        pstmt->setDouble(4, current_price); // Use setDouble for DECIMAL type
        pstmt->setString(5, date);
        pstmt->setString(6, status);
        pstmt->setString(7, notes);
        pstmt->setInt(8, tooth_id);
        pstmt->setInt(9, current_duration_minutes);

        pstmt->executeUpdate(); // Execute the insert statement
        
        // Retrieve the last inserted procedure ID
        std::unique_ptr<sql::Statement> stmt(connection->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT LAST_INSERT_ID();"));
        
        int procedure_id = -1;
        if (res->next()) {
            procedure_id = res->getInt(1);
        }

        // Return success response
        return {{"success", true}, {"message", "Procedure added successfully"}, {"procedure_id", procedure_id}};
        
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}




nlohmann::json DB_Procedure::UpdateProcedureStatus(const nlohmann::json& json) {
        std::cout << "UpdateProcedureStatus in DB_Procedure  called \n";

        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (json.empty()) 
        {
            throw std::invalid_argument("Missing UpdateProcedureStatus request.");
        }

        const int procedure_id = json["procedure_id"];
        const std::string status = json["status"];
   
    try {
        auto pstmt = connection->prepareStatement(R"(
            UPDATE Procedure SET status = ? WHERE id = ?
        )");
        pstmt->setString(1, status);
        pstmt->setInt(2, procedure_id);
        pstmt->executeUpdate();

        return {{"success", true}, {"message", "Procedure status updated"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}