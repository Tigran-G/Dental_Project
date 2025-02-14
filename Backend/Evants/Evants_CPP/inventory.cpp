#include "../Evants_HPP/inventory.hpp"

// AddItem	            Добавить новый товар в инвентарь
void AddItem(const request &req, response &res, DataBase &db){
        std::cout << "AddItem in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.AddItem_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//     UpdateItem	        Обновить информацию о товаре (количество, статус, название)
void UpdateItem(const request &req, response &res, DataBase &db){
        std::cout << "UpdateItem in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.UpdateItem_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    DeleteItem	        Удалить товар из инвентаря
void DeleteItem(const request &req, response &res, DataBase &db){
        std::cout << "DeleteItem in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.DeleteItem_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    GetAllItems	        Получить список всех товаров в инвентаре
void GetAllItems(const request &req, response &res, DataBase &db){
        std::cout << "GetAllItems in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.GetAllItems_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    GetItemById	        Получить информацию о конкретном товаре по id
void GetItemById(const request &req, response &res, DataBase &db){
        std::cout << "GetItemById in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.GetItemById_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    GetLowStockItems	Получить список товаров, которых осталось мало
void GetLowStockItems(const request &req, response &res, DataBase &db){
        std::cout << "GetLowStockItems in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.GetLowStockItems_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    IncreaseStock	    Увеличить количество товара
void IncreaseStock(const request &req, response &res, DataBase &db){
        std::cout << "IncreaseStock in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.IncreaseStock_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    DecreaseStock	    Уменьшить количество товара после использования
void DecreaseStock(const request &req, response &res, DataBase &db){
        std::cout << "DecreaseStock in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.DecreaseStock_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}


//    GetHistory	        Получить историю изменений запасов (если есть логирование)
void GetHistory(const request &req, response &res, DataBase &db){
        std::cout << "GetHistory in inventory called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.GetHistory_Inventory(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}



void InventoryEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/AddItem_Inventory", AddItem);
    evantSwitch.addEvant("/UpdateItem_Inventory", UpdateItem);
    evantSwitch.addEvant("/DeleteItem_Inventory", DeleteItem);
    evantSwitch.addEvant("/GetAllItems_Inventory", GetAllItems);
    evantSwitch.addEvant("/GetItemById_Inventory", GetItemById);
    evantSwitch.addEvant("/GetLowStockItems_Inventory", GetLowStockItems);
    evantSwitch.addEvant("/IncreaseStock_Inventory", IncreaseStock);
    evantSwitch.addEvant("/DecreaseStock_Inventory", DecreaseStock);
    evantSwitch.addEvant("/GetHistory_Inventory", GetHistory);
}