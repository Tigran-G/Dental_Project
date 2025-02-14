#include "../../DataBase/dataBase.hpp"
#include "../../API/evantSwitch.hpp"

#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>
#include <string>
#include <boost/beast.hpp>
#include <boost/asio.hpp>
#include <fstream>
#include <iostream>
#include <boost/beast/core.hpp>
#include <boost/asio/buffer.hpp>
#include <vector>

using request = boost::beast::http::request<boost::beast::http::string_body>;
using response = boost::beast::http::response<boost::beast::http::string_body>; 

    void AddDoctor(const request &req, response &res, DataBase &db);
    void GetDoctors(const request &req, response &res, DataBase &db);
    void Get_Doctor_by_id(const request &req, response &res, DataBase &db);

    void DoctorEvantsInitalaizer(EvantSwitch& evantSwitch);