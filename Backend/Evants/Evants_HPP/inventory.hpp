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

/*
    AddItem	            Добавить новый товар в инвентарь
    UpdateItem	        Обновить информацию о товаре (количество, статус, название)
    DeleteItem	        Удалить товар из инвентаря
    GetAllItems	        Получить список всех товаров в инвентаре
    GetItemById	        Получить информацию о конкретном товаре по id
    GetLowStockItems	Получить список товаров, которых осталось мало
    IncreaseStock	    Увеличить количество товара
    DecreaseStock	    Уменьшить количество товара после использования
    GetHistory	        Получить историю изменений запасов (если есть логирование)
*/

void AddItem(const request &req, response &res, DataBase &db);
void UpdateItem(const request &req, response &res, DataBase &db);
void DeleteItem(const request &req, response &res, DataBase &db);
void GetAllItems(const request &req, response &res, DataBase &db);
void GetItemById(const request &req, response &res, DataBase &db);
void GetLowStockItems(const request &req, response &res, DataBase &db);
void IncreaseStock(const request &req, response &res, DataBase &db);
void DecreaseStock(const request &req, response &res, DataBase &db);
void GetHistory(const request &req, response &res, DataBase &db);




void InventoryEvantsInitalaizer(EvantSwitch& evantSwitch);
