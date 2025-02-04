#include "../Evants_HPP/procedures.hpp"

void AddProcedure_type(const request &req, response &res, DataBase &db){
    std::cout << "AddProcedure in class called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.AddProcedure_type(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void GetProcedures_type(const request &req, response &res, DataBase &db){
    std::cout << "GetProcedures_type in class called \n";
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



void ProcedureEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/add_procedure_type", AddProcedure_type);
    evantSwitch.addEvant("/get_procedures_type", GetProcedures_type);
}