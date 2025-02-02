#pragma once

#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <memory>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <stdexcept>
#include <fstream>

#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/transform_width.hpp>
#include <sstream>

// Database class for handling various operations
class DataBase {
public:
    // Constructor
    explicit DataBase(sql::Connection* conn);

public:

    // User authentication and create an account
    nlohmann::json login(const nlohmann::json& json);
    nlohmann::json Create_an_account(const nlohmann::json& json);
    nlohmann::json Create_User(const nlohmann::json& json);
    nlohmann::json Create_Doctor(const nlohmann::json& json);


public:
    // Documents Methods
    nlohmann::json GetDocumentsInfo(const nlohmann::json& json,const int clinic_id);
    nlohmann::json SaveDocumentInfo(const std::string& name, const std::string& type, const std::string& clinic_id,
                                    const std::string& uploaded_by, const std::vector<char>& file_data);
    
    
public:
    // Patient Methods
    nlohmann::json Create_Patient(const nlohmann::json& json);

public:


    nlohmann::json getClinicInfo(sql::Connection* connection, int clinic_id);


    // Helper function to fetch data from a specific table
    nlohmann::json fetchTableData(sql::Connection* connection, const std::string& tableName, int date);
private:
    // Connection pointer to the MySQL database
    sql::Connection* connection;

};

// Function to establish a connection to the database
sql::Connection* connect(const std::string& login, const std::string& password, const std::string& databaseName);