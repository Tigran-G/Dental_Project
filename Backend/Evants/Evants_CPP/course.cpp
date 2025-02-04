#include "../Evants_HPP/course.hpp"

// void AddPatient(const request &req, response &res, DataBase &db){
//     std::cout << "AddPatients in Patient class called \n";
//     nlohmann::json json = nlohmann::json::parse(req.body());
//     nlohmann::json answerjson;

//     answerjson = db.Create_Patient(json);

//     if(!answerjson.empty()){
//         res.result(boost::beast::http::status::ok);
//     }else{
//         res.result(boost::beast::http::status::unauthorized);
//     }
//     res.set(boost::beast::http::field::content_type, "application/json");
//     res.body() = answerjson.dump();

// }

// void Show_Today_Patient(const request &req, response &res, DataBase &db) {
//     std::cout << "Show_Today_Patient in Patient class called \n";

//     nlohmann::json json = nlohmann::json::parse(req.body());

//     if (!json.contains("doctor_id")) {
//         std::cerr << "Error: 'doctor_id' field is missing in the JSON." << std::endl;
//         res.result(boost::beast::http::status::bad_request);
//         res.body() = R"({"error": "Missing 'doctor_id' field."})";
//         return;
//     }

//     // Извлекаем doctor_id (он уже число в JSON)
//     int doctor_id = json["doctor_id"].get<int>();
//     std::cout << "Show_Today_Patient doctor_id = " << doctor_id << std::endl;

//     nlohmann::json answerjson = db.Show_Today_Patient(json, doctor_id);
//     std::cout << "Answer json Show_Today_Patient = " << answerjson.dump(4) << "\n";

//     res.set(boost::beast::http::field::content_type, "application/json");

//     if (!answerjson.empty()) {
//         res.result(boost::beast::http::status::ok);
//     } else {
//         res.result(boost::beast::http::status::no_content); // 204 вместо 401
//     }

//     res.body() = answerjson.dump();
// }


void Create_course_and_appoitment(const request &req, response &res, DataBase &db){
    std::cout << "Create_course_and_appoitment in Course class called \n";
    
    nlohmann::json json = nlohmann::json::parse(req.body());
    std::cout << "Json = " << json.dump(4) << "\n";
    nlohmann::json json_transfer = json;
    nlohmann::json answerjson;

    // Create_course
    
    answerjson = db.AddCourse(json_transfer);
    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    
    int course_id = answerjson["course_id"];

    //Create_Procedurs
    answerjson = db.AddProcedure(json_transfer);
    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    int procedure_id = answerjson["procedure_id"];

    //Create_Appoitment
    answerjson = db.AddAppointments(json_transfer);
    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    int appointment_id = answerjson["appointment_id"];

     //Procedures_Appointments
    answerjson = db.Procedures_Appointments(procedure_id,appointment_id);
    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }

    if(!answerjson.empty()){
        res.result(boost::beast::http::status::ok);
    }else{
        res.result(boost::beast::http::status::unauthorized);
    }
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();

}

void CoursesEvantsInitalaizer(EvantSwitch& evantSwitch){
    // evantSwitch.addEvant("/add_patients", AddPatient);
    // evantSwitch.addEvant("/get_today_patients",Show_Today_Patient);
    evantSwitch.addEvant("/Create_course_and_appoitment",Create_course_and_appoitment);
}