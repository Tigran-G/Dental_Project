#include "DB_User.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_User::DB_User(sql::Connection* conn):connection(conn){};

std::string DB_User::getCurrentDatabase(sql::Connection* conn) {
    std::cout << "ConnectionPool::getCurrentDatabase called\n";

    try {
        sql::Statement* stmt = conn->createStatement();

        // Выполняем запрос для получения текущей базы данных
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT DATABASE()"));

        std::string currentDbName = "";
        if (res->next()) {
            currentDbName = res->getString(1);  // Получаем имя текущей базы данных
        }

        delete stmt;  // Очищаем ресурсы, связанные с Statement

        std::cout << "Current database: " << currentDbName << "\n";
        return currentDbName;
    } catch (sql::SQLException &e) {
        std::cerr << "Error getting current database: " << e.what() << "\n";
    }

    return "";  // Возвращаем пустую строку в случае ошибки
}


nlohmann::json DB_User::Create_User(const nlohmann::json& json){
        std::cout << "Create_User in DB  called \n";
        
        nlohmann::json answerJson;
        
        std::string current_db_name = this->getCurrentDatabase(connection);

        if (json.empty()) {
            throw std::invalid_argument("Missing Create_User request.");
        }

        std::string role = json["userRole"];
        std::string login = json["login"];
        std::string password = json["passw"];
        int clinic_id = json["clinic_id"];
        int doctor_id = 0;

        try {

            connection->setSchema("Auth");
            
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO user (role, login, password, clinic_id, doctor_id) VALUES (?, ?, ?, ?, ?)            
            )"));
            pstmt->setString(1, role);
            pstmt->setString(2, login);
            pstmt->setString(3, password);
            pstmt->setInt(4, clinic_id);
            pstmt->setInt(5, doctor_id);

       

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
    
    connection->setSchema(current_db_name);

    return answerJson;

}

nlohmann::json DB_User::Create_Doctor(const nlohmann::json& json){
        std::cout << "Create_Doctor in DB  called \n";

        std::cout << json.dump(4);
        nlohmann::json answerJson;

        std::string current_db_name = this->getCurrentDatabase(connection);


        if (json.empty()) 
        {
            throw std::invalid_argument("Missing Create_Doctor request.");
        }

        std::string first_name = json["first_name"];
        std::string last_name = json["last_name"];
        std::string middle_name = json["middle_name"];
        std::string specialization = json["specialization"];
        bool working = json["working"];
        std::string address = json["address"];
        std::string phone = json["phone"];
        std::string email = json["email"];

        std::string role = json["userRole"];
        std::string login = json["login"];
        std::string password = json["passw"]; 
        int clinic_id = json["clinic_id"];


        try {
            //Create_doctor
            Uptr<sql::PreparedStatement> pstmt_doctor(connection->prepareStatement(R"(
                INSERT INTO Doctors (first_name, last_name, middle_name, specialization, working, address, phone, email) VALUES (?, ?, ?, ?, ?, ?, ?, ?)            
            )"));
            pstmt_doctor->setString(1, first_name);
            pstmt_doctor->setString(2, last_name);
            pstmt_doctor->setString(3, middle_name);
            pstmt_doctor->setString(4, specialization);
            pstmt_doctor->setBoolean(5, working);
            pstmt_doctor->setString(6, address);
            pstmt_doctor->setString(7, phone);
            pstmt_doctor->setString(8, email);

            // Выполнение запроса
            pstmt_doctor->executeUpdate();


            std::unique_ptr<sql::Statement> stmt(connection->createStatement());
            std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT LAST_INSERT_ID();"));

            int doctor_id = -1;
            if (res->next()) {
                doctor_id = res->getInt(1);
            }

            connection->setSchema("Auth");

            //Create_user 
            Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
                INSERT INTO user (role, login, password, clinic_id, doctor_id) VALUES (?, ?, ?, ?, ?)            
            )"));
            pstmt->setString(1, role);
            pstmt->setString(2, login);
            pstmt->setString(3, password); 
            pstmt->setInt(4,clinic_id);
            pstmt->setInt(5,doctor_id);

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
    connection->setSchema(current_db_name);

    return answerJson;
}

nlohmann::json DB_User::GetDoctors(const nlohmann::json& json) {
    std::cout << "GetDoctors in DB_User called\n";
    nlohmann::json answerJson;

    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT id, first_name, last_name , middle_name, specialization, working, address, phone, email FROM Doctors
        )"));
        
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        nlohmann::json DoctorsArray = nlohmann::json::array();

        while (res->next()) {
            DoctorsArray.push_back({
                {"id", res->getInt("id")},
                {"first_name", res->getString("first_name")},
                {"last_name", res->getString("last_name")},
                {"middle_name", res->getString("middle_name")},
                {"specialization", res->getString("specialization")},
                {"working", res->getBoolean("working")},
                {"address", res->getString("address")},
                {"phone", res->getString("phone")},
                {"email", res->getString("email")},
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

nlohmann::json DB_User::GetDoctor_by_id(int doctor_id) {
   
    std::cout << "GetDoctor_by_id in DB_User called\n";
    nlohmann::json answerJson;

    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT id, first_name, last_name , middle_name, specialization, working, address, phone, email FROM Doctors WHERE id = ?
        )"));
        pstmt->setInt(1, doctor_id);

        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        nlohmann::json Doctor;

        while (res->next()) {
            Doctor = {
                {"id", res->getInt("id")},
                {"first_name", res->getString("first_name")},
                {"last_name", res->getString("last_name")},
                {"middle_name", res->getString("middle_name")},
                {"specialization", res->getString("specialization")},
                {"working", res->getBoolean("working")},
                {"address", res->getString("address")},
                {"phone", res->getString("phone")},
                {"email", res->getString("email")},
            };
        }

        if (Doctor.empty()) {
            std::cout << "No doctors found in the database.\n";
        }

        answerJson["documents"] = Doctor;
        answerJson["status"] = "success";
        std::cout << "Doctors data: " << answerJson.dump(4) << std::endl;

    } catch (const sql::SQLException &e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        answerJson = {{"status", "error"}, {"message", "Ошибка при получении данных."}};
    }
    std::cout << "GetDoctor_by_id in DB_User answer " << answerJson.dump(4) << std::endl;

    return answerJson;
}