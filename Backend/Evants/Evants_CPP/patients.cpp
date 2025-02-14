#include "../Evants_HPP/patients.hpp"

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

void Show_Today_Patient(const request &req, response &res, DataBase &db) {
    std::cout << "Show_Today_Patient in Patient class called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    nlohmann::json answerjson = db.Show_Today_Patient(json);
    std::cout << "Answer json Show_Today_Patient = " << answerjson.dump(4) << "\n";

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }

    res.body() = answerjson.dump();
}

void Show_Today_Patient_by_doctor_id(const request &req, response &res, DataBase &db) {
    std::cout << "Show_Today_Patient_by_doctor_id in Patient class called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    if (!json.contains("doctor_id")) {
        std::cerr << "Error: 'doctor_id' field is missing in the JSON." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = R"({"error": "Missing 'doctor_id' field."})";
        return;
    }

    // Извлекаем doctor_id (он уже число в JSON)
    int doctor_id = json["doctor_id"].get<int>();
    std::cout << "Show_Today_Patient_by_doctor_id = " << doctor_id << std::endl;

    nlohmann::json answerjson = db.Show_Today_Patient_by_doctor_id(json, doctor_id);
    std::cout << "Answer json Show_Today_Patient_by_doctor_id = " << answerjson.dump(4) << "\n";

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }

    res.body() = answerjson.dump();
}


void Search_Patient(const request &req, response &res, DataBase &db) {
    std::cout << "Search_Patient in Patient class called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    nlohmann::json answerjson = db.Search_Patient(json);

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }
    res.body() = answerjson.dump();
    std::cout << "Answer json Search_Patient = " << answerjson.dump(4) << "\n";
}

void Get_All_Patient_info(const request &req, response &res, DataBase &db) {
    std::cout << "Get_All_Patient_info in Patient class called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    nlohmann::json answerjson = db.Get_All_Patient_info(json);

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }
    res.body() = answerjson.dump();
    std::cout << "Answer json Get_All_Patient_info = " << answerjson.dump(4) << "\n";
}



void PatientsEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/add_patients", AddPatient);
    evantSwitch.addEvant("/get_today_patients",Show_Today_Patient);
    evantSwitch.addEvant("/get_today_patients_by_doctor_id",Show_Today_Patient_by_doctor_id);
    evantSwitch.addEvant("/Search_Patient",Search_Patient);
    evantSwitch.addEvant("/Get_All_Patient_info",Get_All_Patient_info);
}