#include "../Evants_HPP/account_create.hpp"

// void Create_an_account(const request &req, response &res, DataBase &db){
    
//     nlohmann::json json = nlohmann::json::parse(req.body());
//     nlohmann::json answerjson;

//     answerjson = db.Create_an_account(json);
//     std::string db_name = answerjson["db_name"];

//     bool create_db = db.CreateDatabaseAndTables(db_name);
//     if(!create_db){
//         res.result(boost::beast::http::status::unauthorized);
//     }
    
//     if(!answerjson.empty()){
//         res.result(boost::beast::http::status::ok);
//     }else{
//         res.result(boost::beast::http::status::unauthorized);
//     }
//     res.set(boost::beast::http::field::content_type, "application/json");
//     res.body() = answerjson.dump();
// }


void login(const request &req, response &res, DataBase &db){
    std::cout << "Login is called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());

    nlohmann::json answerJson;
    answerJson = db.login(json);

    if(!answerJson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerJson.dump();
}

void getClinicInfo(const request &req, response &res, DataBase &db){
    std::cout << "getClinicInfo is called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());

    nlohmann::json answerJson;
    int clinic_id = json["clinic_id"];
    answerJson = db.getClinicInfo(clinic_id);

    if(!answerJson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerJson.dump();
}


void Create_an_account_EvantsInitalaizer(EvantSwitch& evantSwitch){
   // evantSwitch.addEvant("/create_an_acount", Create_an_account);
    evantSwitch.addEvant("/login", login);
    evantSwitch.addEvant("getClinicInfo",getClinicInfo);
}