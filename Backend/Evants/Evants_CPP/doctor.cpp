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

void Get_Doctor_by_id(const request &req, response &res, DataBase &db){
        std::cout << "Get_Doctor_by_id in Doctor class called \n";
        nlohmann::json json = nlohmann::json::parse(req.body());
        nlohmann::json answerjson;
        int doctor_id = 0;
        
        if (!json.contains("doctor_id")) {
            std::cerr << "Error: 'doctor_id' field is missing in the JSON." << std::endl;
            res.result(boost::beast::http::status::bad_request);
            res.body() = R"({"error": "Missing 'doctor_id' field."})";
            return;
        }

        doctor_id = json["doctor_id"];

        answerjson = db.GetDoctor_by_id(doctor_id);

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
    evantSwitch.addEvant("/get_doctor_by_id", Get_Doctor_by_id);
    evantSwitch.addEvant("/AddDoctor", AddDoctor);

}