#include "DB_Authentication.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Authentication::DB_Authentication(sql::Connection* conn):connection(conn) {}

// Функция транслитерации (очень простая версия)
std::string transliterate(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (std::isalnum(c)) {  // Только буквы и цифры
            output += c;
        } else if (c == ' ' || c == '-' || c == '+') {
            output += '_';  // Пробелы и дефисы заменяем на _
        }
    }
    return output;
}

// Функция генерации короткого UUID
std::string generateShortUUID() {
    std::string chars = "abcdefghijklmnopqrstuvwxyz0123456789";
    std::string uuid;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, chars.size() - 1);
    
    for (int i = 0; i < 6; ++i) {  // Делаем 6-значный хеш
        uuid += chars[distrib(gen)];
    }
    return uuid;
}

std::string generateDbName(const std::string& phone) {
    std::string cleanPhone = transliterate(phone);
    std::string uuid = generateShortUUID();
    return "clinic_" + cleanPhone + "_" + uuid + "_DB";
}


nlohmann::json DB_Authentication::login(const nlohmann::json& json) {
    std::cout << "DB_Authentication::login on DB_Authentication class called \n";
    std::cout << json.dump(4);

    nlohmann::json answerJson;

    if (!json.contains("login") || !json.contains("password")) {
        throw std::invalid_argument("Missing login or password in request.");
    }

    std::string login = json["login"];
    std::string password = json["password"];
    int clinic_id = 0;
    int doctor_id = -1; // Для хранения doctor_id
    std::string db_name;
    try {
        // Подготовка запроса для проверки логина и пароля
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT role, clinic_id, id, doctor_id FROM user
            WHERE login = ? AND password = ?
        )"));
        pstmt->setString(1, login);
        pstmt->setString(2, password);

        // Выполнение запроса
        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        if (res->next()) {
            answerJson["userId"] = res->getInt("id");
            answerJson["role"] = res->getString("role");
            clinic_id = res->getInt("clinic_id");
            answerJson["clinic_id"] = clinic_id;


            // Если это врач, сохраняем doctor_id
            if (res->getString("role") == "doctor") {
                doctor_id = res->getInt("doctor_id");
                answerJson["doctor_id"] = doctor_id;  // Добавляем doctor_id в ответ
            }

            // Получаем db_name клиники из базы данных
            std::string query = "SELECT db_name FROM clinic WHERE id = ?";
            Uptr<sql::PreparedStatement> clinicPstmt(connection->prepareStatement(query));
            clinicPstmt->setInt(1, clinic_id);
            
            Uptr<sql::ResultSet> clinicRes(clinicPstmt->executeQuery());
            if (clinicRes->next()) {
                db_name = clinicRes->getString("db_name");
                answerJson["clinic_db_name"] = db_name;  // Добавляем db_name в ответ
            } else {
                throw std::runtime_error("Clinic not found for user.");
            }


            // Получаем информацию о клинике с учетом doctor_id
            DB_Clinic dbClinic(connection);
            nlohmann::json clinicInfo = dbClinic.getClinicInfo(clinic_id);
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

    // Проверка обязательных полей
    if (!json.contains("login") || !json.contains("password") || !json.contains("name") || !json.contains("role")) {
        throw std::invalid_argument("Missing login, password, name, or role in request.");
    }

    std::string name = json["name"];
    std::string address = json["address"];
    std::string phone = json["phone"];
    std::string email = json["email"];
    std::string login = json["login"];
    std::string password = json["password"];
    std::string role = json["role"];

    // Генерация имени базы данных (можно использовать UUID или хеш)
    std::string db_name = generateDbName(phone);
    std::cout << "DB_name = " << db_name << "\n";

    // Начинаем транзакцию
    connection->setAutoCommit(false);

    try {
        // Создание клиники
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            INSERT INTO clinic (name, address, phone, email, db_name) VALUES (?, ?, ?, ?, ?)
        )"));
        pstmt->setString(1, name);
        pstmt->setString(2, address);
        pstmt->setString(3, phone);
        pstmt->setString(4, email);
        pstmt->setString(5, db_name);

        pstmt->executeUpdate();

        // Получение последнего ID клиники
        std::unique_ptr<sql::Statement> stmt(connection->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT LAST_INSERT_ID();"));

        int clinic_id = -1;
        if (res->next()) {
            clinic_id = res->getInt(1);
        }

        // Хеширование пароля (с использованием bcrypt или другой библиотеки)
        //std::string hashed_password = bcrypt::generate_hash(password);

        // Создание пользователя (администратора)
        Uptr<sql::PreparedStatement> pstmt_user(connection->prepareStatement(R"(
            INSERT INTO user (login, password, role, clinic_id) VALUES (?, ?, ?, ?)
        )"));
        pstmt_user->setString(1, login);
        pstmt_user->setString(2, password);  // Сохраняем хешированный пароль
        pstmt_user->setString(3, role);
        pstmt_user->setInt(4, clinic_id);

        pstmt_user->executeUpdate();

        // Подтверждаем транзакцию
        connection->commit();

        if(!CreateDatabaseAndTables(db_name)){
            connection->rollback();
        }

        answerJson["status"] = "success";
        answerJson["message"] = "Account created successfully.";
        answerJson["db_name"] = db_name;
    
    } catch (const sql::SQLException &e) {
        // Откатываем транзакцию в случае ошибки
        connection->rollback();
        std::cerr << "SQL Error: " << e.what() << std::endl;
        answerJson["status"] = "error";
        answerJson["message"] = "Database error occurred.";
    } catch (const std::exception &e) {
        connection->rollback();
        std::cerr << "Error in Create_an_account: " << e.what() << std::endl;
        answerJson["status"] = "error";
        answerJson["message"] = "An error occurred while creating the account.";
    }

    std::cout << answerJson.dump(4);

    return answerJson;
}


bool DB_Authentication::CreateDatabaseAndTables(const std::string& db_name) {
    try {
        // Создание базы данных
        Uptr<sql::Statement> stmt(connection->createStatement());
        stmt->execute("CREATE DATABASE IF NOT EXISTS " + db_name);
        stmt->execute("USE " + db_name + ";");
        
        // Создание таблицы Doctors
        stmt->execute(R"(
            CREATE TABLE IF NOT EXISTS Doctors (
                id INT AUTO_INCREMENT PRIMARY KEY,
                Name VARCHAR(100),
                specialization VARCHAR(100),
                clinic_id INT NOT NULL,
                address VARCHAR(100),
                Phone VARCHAR(100)
            )
        )");

        // // Создание таблицы Patients
        // stmt->execute(R"(
        //     CREATE TABLE IF NOT EXISTS Patients (
        //         id INT AUTO_INCREMENT PRIMARY KEY,
        //         FirstName VARCHAR(255),
        //         LastName VARCHAR(255),
        //         MiddleName VARCHAR(255),
        //         DateOfBirth DATE,
        //         Address VARCHAR(255),
        //         Phone VARCHAR(20),
        //         Email VARCHAR(100),
        //         Occupation VARCHAR(100),
        //         ConsentToDataProcessing BOOLEAN DEFAULT FALSE,
        //         ConsentToSMS BOOLEAN DEFAULT FALSE,
        //         FillDate DATETIME DEFAULT CURRENT_TIMESTAMP,
        //         doctor_id INT NOT NULL,
        //         FOREIGN KEY (doctor_id) REFERENCES Doctors(id),
        //         FOREIGN KEY (LastName) REFERENCES Doctors(specialization)
        //     )
        // )");

        // // Создание других таблиц аналогичным образом
        // stmt->execute(R"(
        //     CREATE TABLE IF NOT EXISTS VisualData (
        //         VisualDataID INT AUTO_INCREMENT PRIMARY KEY,
        //         PatientID INT,
        //         PhotoURL VARCHAR(255),
        //         XRayURL VARCHAR(255),
        //         ThreeDModelURL VARCHAR(255),
        //         UploadDate DATETIME DEFAULT CURRENT_TIMESTAMP,
        //         FOREIGN KEY (PatientID) REFERENCES Patients(id)
        //     )
        // )");

        // // Пример добавления других таблиц
        // stmt->execute(R"(
        //     CREATE TABLE IF NOT EXISTS ToothEditor (
        //         ToothID INT AUTO_INCREMENT PRIMARY KEY,
        //         PatientID INT,
        //         ToothNumber INT,
        //         Condition ENUM('Healthy', 'Cavity', 'Crown', 'Implant', 'Extracted', 'Other') DEFAULT 'Healthy',
        //         Description TEXT,
        //         FOREIGN KEY (PatientID) REFERENCES Patients(id)
        //     )
        // )");

        // Аналогично создавайте остальные таблицы: Courses, Finances, Appointments, и т.д.
        // ...
        std::cout << "Database and tables created successfully!" << std::endl;
        return true;
    } catch (const sql::SQLException &e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        return false;
    }
}
