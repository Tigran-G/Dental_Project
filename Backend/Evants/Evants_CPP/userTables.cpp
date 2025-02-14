#include "../Evants_HPP/userTable.hpp"
#include "../Evants_HPP/doctor.hpp"




void AddUser(const request &req, response &res, DataBase &db){
    std::cout << "AddUser in userTables.cpp called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    std::string is_doctor = json["userRole"];
    if(is_doctor == "doctor"){
        try{
            AddDoctor(req,res,db);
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
    evantSwitch.addEvant("/add-user", AddUser);
}