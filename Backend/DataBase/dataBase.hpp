#pragma once

#include "DB_Documents.hpp"
#include "DB_Patient.hpp"
#include "DB_User.hpp"
#include "DB_Authentication.hpp"
#include "DB_Clinic.hpp"
#include "DB_Appointments.hpp"
#include "DB_Procedure.hpp"
#include "DB_Course.hpp"
#include "DB_Finance.hpp"
#include "DB_Inventory.hpp"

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
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/asio.hpp>
#include <boost/beast/http/verb.hpp>

class DataBase : public DB_Documents,
                 public DB_Appointments,
                 public DB_Patient,
                 public DB_User,
                 public DB_Authentication,
                 public DB_Clinic,
                 public DB_Procedure,
                 public DB_Course,
                 public DB_Finance,
                 public DB_Inventory{
public:
    // Constructor
    DataBase(sql::Connection* conn);

    // Helper function to fetch data from a specific table
    nlohmann::json fetchTableData(sql::Connection* connection, const std::string& tableName, int date);

private:
    // Connection pointer to the MySQL database
    sql::Connection* connection;

};

// Function to establish a connection to the database
sql::Connection* connect(const std::string& login, const std::string& password, const std::string& databaseName);