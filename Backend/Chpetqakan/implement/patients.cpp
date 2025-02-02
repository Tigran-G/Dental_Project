#include "../includes/patients.hpp"

void AddPatient(const request &req, response &res, DataBase &db){
    std::cout << "AddPatients in Patient class called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.Create_Patient(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}
void PatientsEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/add_patients", AddPatient);
}