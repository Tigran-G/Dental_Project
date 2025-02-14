#pragma once

#include "../../DataBase/dataBase.hpp"
#include "../../API/evantSwitch.hpp"

#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

using request = boost::beast::http::request<boost::beast::http::string_body>;
using response = boost::beast::http::response<boost::beast::http::string_body>; 
using FunctionPtr = void(*)(const request&, response&, DataBase&);

    
void get_stats_by_doctor_id(const request &req, response &res, DataBase &db);
void get_stats(const request &req, response &res, DataBase &db);
void get_notifications(const request &req, response &res, DataBase &db);
void get_notifications_by_doctor_id(const request &req, response &res, DataBase &db);

void InfoEvantsInitalaizer(EvantSwitch& evantSwitch);