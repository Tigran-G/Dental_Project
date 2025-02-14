#include "../Evants_HPP/appointments.hpp"

void AddAppointments_visit(const request &req, response &res, DataBase &db){
    std::cout << "AddAppointments_visit in Appointment called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    answerjson = db.AddAppointments_visit(json);

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void AddAppointments(const request &req, response &res, DataBase &db){
    std::cout << "AddAppointments called \n";
    nlohmann::json json = nlohmann::json::parse(req.body());
    nlohmann::json answerjson;

    if(db.AddAppointments(json)){
        answerjson["status"] = "success";
    }

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void Get_Today_Appointments(const request &req, response &res, DataBase &db) {
    std::cout << "Get_Today_Appointments in Appointment called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    nlohmann::json answerjson = db.Get_Today_Appointments(json);
    std::cout << "Answer json Get_Today_Appointments = " << answerjson.dump(4) << "\n";

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }

    res.body() = answerjson.dump();
}

void Get_Today_Appointments_by_doctor_id(const request &req, response &res, DataBase &db) {
    std::cout << "get_today_appointments_by_doctor_id in Appointment called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    if (!json.contains("doctor_id")) {
        std::cerr << "Error: 'doctor_id' field is missing in the JSON." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = R"({"error": "Missing 'doctor_id' field."})";
        return;
    }

    // Извлекаем doctor_id (он уже число в JSON)
    int doctor_id = json["doctor_id"].get<int>();
    std::cout << "Get_Today_Appointments_by_doctor_id / doctor_id = " << doctor_id << std::endl;

    nlohmann::json answerjson = db.Get_Today_Appointments_by_doctor_id(doctor_id);
    std::cout << "Answer json Get_Today_Appointments_by_doctor_id = " << answerjson.dump(4) << "\n";

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }

    res.body() = answerjson.dump();
}



void AppointmentsEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/AddAppointments_visit", AddAppointments_visit);
    evantSwitch.addEvant("/AddAppointments",AddAppointments);
    evantSwitch.addEvant("/get_today_appointments",Get_Today_Appointments);
    evantSwitch.addEvant("/get_today_appointments_by_doctor_id",Get_Today_Appointments_by_doctor_id);
}