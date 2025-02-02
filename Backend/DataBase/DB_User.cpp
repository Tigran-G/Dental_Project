#include "DB_User.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_User::DB_User(sql::Connection* conn):connection(conn){};


nlohmann::json DB_User::Create_User(const nlohmann::json& json){
            std::cout << "Create_User in DB  called \n";


        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (json.empty()) {
            throw std::invalid_argument("Missing Create_User request.");
        }

        std::string user_name = json["userName"];
        std::string user_address = json["userAddress"];
        std::string user_phone = json["userPhone"];
        std::string role = json["userRole"];
        std::string login = json["login"];
        std::string password = json["password"]; 

        try {
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO Users (user_name, user_address, user_phone, role, login, password) VALUES (?, ?, ?)            
            )"));
            pstmt->setString(1, user_name);
            pstmt->setString(2, user_address);
            pstmt->setString(3, user_phone);
            pstmt->setString(4, role);
            pstmt->setString(5, login);
            pstmt->setString(6, password); 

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

nlohmann::json DB_User::Create_Doctor(const nlohmann::json& json){
        std::cout << "Create_Doctor in DB  called \n";

        std::cout << json.dump(4);
        nlohmann::json answerJson;

        if (json.empty()) 
        {
            throw std::invalid_argument("Missing Create_Doctor request.");
        }

        std::string user_name = json["userName"];
        std::string user_address = json["userAddress"];
        std::string user_phone = json["userPhone"];
        std::string role = json["userRole"];
        std::string doctor_specialization = json["doctorSpecialization"];
        std::string login = json["login"];
        std::string password = json["password"]; 

        try {
            //Create_user 
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO Users (user_name, user_address, user_phone, role, login, password) VALUES (?, ?, ?, ?, ?, ?)            
            )"));
            pstmt->setString(1, user_name);
            pstmt->setString(2, user_address);
            pstmt->setString(3, user_phone);
            pstmt->setString(4, role);
            pstmt->setString(5, login);
            pstmt->setString(6, password); 

            // Выполнение запроса
            pstmt->executeUpdate();

            //Create_doctor
            Uptr<sql::PreparedStatement> pstmt_doctor(connection->prepareStatement(R"(
                INSERT INTO Doctors (user_name, user_address, user_phone, doctorspecialization) VALUES (?, ?, ?, ?)            
            )"));
            pstmt_doctor->setString(1, user_name);
            pstmt_doctor->setString(2, user_address);
            pstmt_doctor->setString(3, user_phone);
            pstmt_doctor->setString(4, doctor_specialization);
        

            // Выполнение запроса
            pstmt_doctor->executeUpdate();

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

nlohmann::json DB_User::GetDoctors(const nlohmann::json& json) {
    std::cout << "GetDoctors in DB_User called\n";
    nlohmann::json answerJson;

    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT id, user_name, doctorspecialization, user_phone, user_address FROM Doctors
        )"));

        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        nlohmann::json DoctorsArray = nlohmann::json::array();

        while (res->next()) {
            DoctorsArray.push_back({
                {"id", res->getInt("id")},
                {"user_name", res->getString("user_name")},
                {"doctorspecialization", res->getString("doctorspecialization")},
                {"user_phone", res->getString("user_phone")},
                {"user_address", res->getString("user_address")}
            });
        }

        if (DoctorsArray.empty()) {
            std::cout << "No doctors found in the database.\n";
        }

        answerJson["documents"] = DoctorsArray;
        answerJson["status"] = "success";
        std::cout << "Doctors data: " << answerJson.dump(4) << std::endl;

    } catch (const sql::SQLException &e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        answerJson = {{"status", "error"}, {"message", "Ошибка при получении данных."}};
    }
    std::cout << "GetDoctors in DB_User answer " << answerJson.dump(4) << std::endl;

    return answerJson;
}
