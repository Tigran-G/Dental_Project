#include "../Evants_HPP/sentinfo.hpp"


void get_stats(const request &req, response &res, DataBase &db){
    std::cout << "get_stats in sentinfo called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    long patient_count = 0;
    answerjson = db.get_patients_count(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}


void get_stats_by_doctor_id(const request &req, response &res, DataBase &db){
    std::cout << "get_stats_by_doctor_id in sentinfo called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.get_patients_count_by_doctor_id(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void get_notifications(const request &req, response &res, DataBase &db){
    std::cout << "get_notifications in sentinfo called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.GetProcedures_type(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void get_notifications_by_doctor_id(const request &req, response &res, DataBase &db){
    std::cout << "get_notifications_by_doctor_id in sentinfo called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.GetProcedures_type(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}



void InfoEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/get_stats_by_doctor_id", get_stats_by_doctor_id);   
    evantSwitch.addEvant("/get_stats", get_stats);
    evantSwitch.addEvant("/get_notifications_by_doctor_id", get_notifications_by_doctor_id);
    evantSwitch.addEvant("/get_notifications", get_notifications);
}