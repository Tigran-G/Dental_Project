#include "../includes/doctor.hpp"

void Doctor::AddDoctor(const request &req, response &res, DataBase &db){
    std::cout << "AddDoctor in Doctor class called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.Create_Doctor(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}