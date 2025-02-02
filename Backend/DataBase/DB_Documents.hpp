#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>
#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/transform_width.hpp>

class DB_Documents{
public:
    DB_Documents(sql::Connection* );
    
public:
    nlohmann::json GetDocumentsInfo(const nlohmann::json& json,const int clinic_id);
    nlohmann::json SaveDocumentInfo(const std::string& name, const std::string& type, const std::string& clinic_id,
                                    const std::string& uploaded_by, const std::vector<char>& file_data);
    
private:
    sql::Connection* connection;
public:
};