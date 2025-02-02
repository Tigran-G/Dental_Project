#include "DB_Procedure.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Procedure::DB_Procedure(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Procedure::AddProcedure(const nlohmann::json& json){
        std::cout << "AddProcedure in DB_Procedure  called \n";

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
                INSERT INTO Procedures (name, description, duration_minutes, price, category, created_at) 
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
    std::cout << "GetProcedures_type in DB_Procedure  called \n";

    nlohmann::json Procedures = nlohmann::json::array(); // Создаем JSON-массив для всех пациентов

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT * FROM Procedures_Type
        )"));

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        while (res->next()) { // Итерируем по всем записям
            nlohmann::json Procedure;
            Procedure["id"] = res->getInt("id");
            Procedure["name"] = res->getString("name");
            Procedure["description"] = res->getString("description");
            Procedure["duration_minutes"] = res->getString("duration_minutes");
            Procedure["price"] = res->getString("price");
            Procedure["category"] = res->getString("category");
            Procedure["created_at"] = res->getString("created_at");

            Procedures.push_back(Procedure); // Добавляем пациента в массив
        }

        if (Procedures.empty()) {
            return {{"message", "No Procedures found for this doctor."}};
        }

    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in Show_Today_Patient: " << e.what() << std::endl;
        return {{"error", "Database error occurred."}};
    }

    std::cout << "Procedure_type answer = " << Procedures.dump(4) << "\n";
    return Procedures;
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