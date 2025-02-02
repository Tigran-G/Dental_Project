#include "DB_Authentication.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Authentication::DB_Authentication(sql::Connection* conn):connection(conn){};

nlohmann::json DB_Authentication::login(const nlohmann::json& json) {
    std::cout << json.dump(4);


    nlohmann::json answerJson;
    

    if (!json.contains("login") || !json.contains("password")) {
        throw std::invalid_argument("Missing login or password in request.");
    }

    std::string login = json["login"];
    std::string password = json["password"]; 
    int clinic_id;

    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT role, clinic_id, id FROM Users
            WHERE login = ? AND password = ?
        )"));
        pstmt->setString(1, login);
        pstmt->setString(2, password);
        
        

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        if (res->next()) {
            answerJson["userId"] = res->getInt("id");
            answerJson["role"] = res->getString("role");
            clinic_id = res->getInt("clinic_id");
            answerJson["clinic_id"] = clinic_id;

            // Получаем информацию о клинике по clinic_id
            DB_Clinic dbClinic(connection);
            nlohmann::json clinicInfo = dbClinic.getClinicInfo(connection, clinic_id);
            answerJson["clinicInfo"] = clinicInfo;

        } else {
            throw std::runtime_error("Invalid login credentials.");
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in login: " << e.what() << std::endl;
        throw;
    }
    std::cout << answerJson.dump(4);

    return answerJson;
}


nlohmann::json DB_Authentication::Create_an_account(const nlohmann::json& json){
        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (!json.contains("login") || !json.contains("password") || !json.contains("role")) {
            throw std::invalid_argument("Missing login or password in request.");
        }
        std::string login = json["login"];
        std::string password = json["password"]; 
        std::string role = json["role"];

        try {
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO Users (login, password, role) VALUES (?, ?, ?)            
            )"));
            pstmt->setString(1, login);
            pstmt->setString(2, password); 
            pstmt->setString(3, role);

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