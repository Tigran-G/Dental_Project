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


void Create_course_and_appoitment(const request &req, response &res, DataBase &db) {
    std::cout << "Create_course_and_appointment in Course class called \n";
    
    nlohmann::json json = nlohmann::json::parse(req.body());
    std::cout << "Json = " << json.dump(4) << "\n";
    
    nlohmann::json answerjson;

    // Create_course
    answerjson = db.AddCourse(json);
    if (!answerjson.contains("course_id")) {
        std::cerr << "Ошибка: курс не был добавлен." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = "{\"error\": \"Course creation failed\"}";
        res.set(boost::beast::http::field::content_type, "application/json");
        return;
    }
    int course_id = answerjson["course_id"];
    json["course_id"] = course_id;

    // Create_Procedure
    answerjson = db.AddProcedure(json);
    if (!answerjson.contains("procedure_id")) {
        std::cerr << "Ошибка: процедура не была добавлена." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = "{\"error\": \"Procedure creation failed\"}";
        res.set(boost::beast::http::field::content_type, "application/json");
        return;
    }
    int procedure_id = answerjson["procedure_id"];
    json["procedure_id"] = procedure_id;


    // Create_Appointment
    answerjson = db.AddAppointments(json);
    if (!answerjson.contains("appointment_id")) {
        std::cerr << "Ошибка: назначение не было добавлено." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = "{\"error\": \"Appointment creation failed\"}";
        res.set(boost::beast::http::field::content_type, "application/json");
        return;
    }
    int appointment_id = answerjson["appointment_id"];
    json["appointment_id"] = appointment_id;



    // Procedures_Appointments
    std::cout << "db.Procedures_Appointments(procedure_id, appointment_id);= " << answerjson.dump(4) << "END \n";
    answerjson = db.Procedures_Appointments(procedure_id, appointment_id);
    if (answerjson.empty()) {
        std::cerr << "Ошибка: связь между процедурой и назначением не установлена." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = "{\"error\": \"Failed to link procedure and appointment\"}";
        res.set(boost::beast::http::field::content_type, "application/json");
        return;
    }

    res.result(boost::beast::http::status::ok);
    res.set(boost::beast::http::field::content_type, "application/json");
    res.body() = answerjson.dump();
}

void GetActiveCoursePatient(const request &req, response &res, DataBase &db) {

    std::cout << "GetActiveCoursePatient in Course class called \n";

    nlohmann::json json = nlohmann::json::parse(req.body());

    if (!json.contains("patient_id")) {
        std::cerr << "Error: 'patient_id' field is missing in the JSON." << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.body() = R"({"error": "Missing 'doctor_id' field."})";
        return;
    }

    // Извлекаем patient_id (он уже число в JSON)
    int patient_id = json["patient_id"].get<int>();
    std::cout << "GetActiveCoursePatient patient_id = " << patient_id << std::endl;

    nlohmann::json answerjson = db.GetActiveCoursePatient(patient_id);
    std::cout << "Answer json GetActiveCoursePatient = " << answerjson.dump(4) << "\n";

    res.set(boost::beast::http::field::content_type, "application/json");

    if (!answerjson.empty()) {
        res.result(boost::beast::http::status::ok);
    } else {
        res.result(boost::beast::http::status::no_content); // 204 вместо 401
    }

    res.body() = answerjson.dump();
}


void CoursesEvantsInitalaizer(EvantSwitch& evantSwitch){
    // evantSwitch.addEvant("/add_patients", AddPatient);
    // evantSwitch.addEvant("/get_today_patients",Show_Today_Patient);
    evantSwitch.addEvant("/Create_course_and_appoitment",Create_course_and_appoitment);
    evantSwitch.addEvant("/GetActiveCoursePatient",GetActiveCoursePatient);
}