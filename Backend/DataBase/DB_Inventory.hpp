#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Inventory{
public:
    DB_Inventory(sql::Connection* );
    
public:   
   
    nlohmann::json AddItem_Inventory(const nlohmann::json& json);
    nlohmann::json UpdateItem_Inventory(const nlohmann::json& json);
    nlohmann::json DeleteItem_Inventory(const nlohmann::json& json); 
    nlohmann::json GetAllItems_Inventory(const nlohmann::json& json);
    nlohmann::json GetItemById_Inventory(const nlohmann::json& json);
    nlohmann::json GetLowStockItems_Inventory(const nlohmann::json& json);
    nlohmann::json IncreaseStock_Inventory(const nlohmann::json& json);
    nlohmann::json DecreaseStock_Inventory(const nlohmann::json& json);
    nlohmann::json GetHistory_Inventory(const nlohmann::json& json);
    void LogInventoryChange(int item_id, const std::string& action, int quantity, int user_id);


private:
    sql::Connection* connection;
public:
};