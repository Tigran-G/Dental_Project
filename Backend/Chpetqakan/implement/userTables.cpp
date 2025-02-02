#include "../includes/userTable.hpp"
#include "../includes/doctor.hpp"



void login(const request &req, response &res, DataBase &db){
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

void Create_an_account(const request &req, response &res, DataBase &db){
    
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.Create_an_account(json);
    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();
}

void AddUser(const request &req, response &res, DataBase &db){
    std::cout << "AddUser in userTables.cpp called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    std::string is_doctor = json["userRole"];
    if(is_doctor == "doctor"){
        try{
            Doctor doctor;
            doctor.AddDoctor(req,res,db);
        }catch(std::exception& ex){
            std::cout << ex.what() << std::endl;
        }
        return;
    }

    answerjson = db.Create_User(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void usersEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/login", login);
    evantSwitch.addEvant("/create_an_acount", Create_an_account);
    evantSwitch.addEvant("/add-user", AddUser);
}