#include "../Evants_HPP/doctor.hpp"

void AddDoctor(const request &req, response &res, DataBase &db){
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

void GetDoctors(const request &req, response &res, DataBase &db){
        std::cout << "GetDoctors in Doctor class called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;

        answerjson = db.GetDoctors(json);

        if(!answerjson.empty()){
            res.result(boost::beast::http::status::ok);
        }else{
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerjson.dump();
}

void DoctorEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/get_doctors", GetDoctors);
}