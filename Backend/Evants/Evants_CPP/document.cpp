#include "../Evants_HPP/document.hpp"

namespace beast = boost::beast;
namespace http = boost::beast::http;
namespace asio = boost::asio;

void Getdocuments(const request &req, response &res, DataBase &db) {

    std::cout << "Get Documents Backend\n";

    nlohmann::json json;
    try {
        // Парсим JSON из тела запроса
        json = nlohmann::json::parse(req.body());
        if (json.is_discarded()) {
            throw std::invalid_argument("Invalid JSON format.");
        }

        std::cout << "Received JSON: " << json.dump() << std::endl;
        // Проверяем наличие поля clinic_id и его тип
       if (!json.contains("clinic_id")) {
            std::cerr << "Error: 'clinic_id' field is missing in the JSON." << std::endl;
            throw std::invalid_argument("Missing 'clinic_id' field.");
        }

        // Извлекаем clinic_id
        int clinic_id = std::stoi(json["clinic_id"].get<std::string>());
        std::cout << "GetDocuments clinic_id = " << clinic_id << std::endl;

        // Получаем данные из базы данных
        nlohmann::json answerJson = db.GetDocumentsInfo(json, clinic_id);
        //std::cout << "Print AnswerJson in Get doucments = " << answerJson.dump(4) << "\n";
        if (!answerJson.empty()) {
            res.result(boost::beast::http::status::ok);
        } else {
            res.result(boost::beast::http::status::unauthorized);
        }
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = answerJson.dump();

    } catch (const std::exception &e) {
        // Обрабатываем ошибки
        std::cerr << "Error: " << e.what() << std::endl;
        res.result(boost::beast::http::status::bad_request);
        res.set(boost::beast::http::field::content_type, "application/json");
        res.body() = R"({"error": "Invalid request."})";
    }

    std::cout << "END\n";
}



void Savedocuments(const request &req, response &res, DataBase &db) {
    std::cout << "Upload Document Backend\n";

    if (req.method() == http::verb::post && req.target() == "/upload-document") {
        try {
            // Проверяем тип содержимого
            std::string content_type = req[http::field::content_type].to_string();
            if (content_type.find("multipart/form-data") == std::string::npos) {
                throw std::invalid_argument("Invalid Content-Type. Expected multipart/form-data.");
            }

            // Парсинг `multipart/form-data`
            std::string boundary = "--" + content_type.substr(content_type.find("boundary=") + 9);
            std::string body = req.body();

            // Разбиваем тело запроса по границе
            std::vector<std::string> parts;
            size_t pos = 0, prev_pos = 0;
            while ((pos = body.find(boundary, prev_pos)) != std::string::npos) {
                parts.push_back(body.substr(prev_pos, pos - prev_pos));
                prev_pos = pos + boundary.length() + 2; // Учитываем CRLF
            }

            // Парсим каждую часть
            std::string name, type, clinic_id;
            std::vector<char> file_data;
            for (const auto& part : parts) {
                if (part.find("Content-Disposition: form-data;") != std::string::npos) {
                    if (part.find("name=\"name\"") != std::string::npos) {
                        name = ExtractValue(part);
                    } else if (part.find("name=\"type\"") != std::string::npos) {
                        type = ExtractValue(part);
                    } else if (part.find("name=\"clinic_id\"") != std::string::npos) {
                        clinic_id = ExtractValue(part);
                    } else if (part.find("name=\"file_data\"") != std::string::npos) {
                        file_data = ExtractFileData(part);
                    }
                }
            }

            // Проверяем обязательные поля
            if (name.empty() || type.empty() || clinic_id.empty() || file_data.empty()) {
                throw std::invalid_argument("Missing required fields in the form data.");
            }

            // Сохраняем данные в базу и получаем ответ
            nlohmann::json db_response = db.SaveDocumentInfo(name, type, clinic_id, "1", file_data);

            // Логируем ответ базы данных
            std::cout << "Print AnswerJson in Get documents = " << db_response.dump(4) << "\n";

            // Формируем успешный ответ
            res.result(http::status::ok);
            res.set(http::field::content_type, "application/json");
            res.body() = db_response.dump();
            res.prepare_payload();
        } catch (const std::exception& e) {
            nlohmann::json error_response = {{"status", "error"}, {"message", e.what()}};
            res.result(http::status::bad_request);
            res.set(http::field::content_type, "application/json");
            res.body() = error_response.dump();
            res.prepare_payload();
        }
    } else {
        res.result(http::status::not_found);
        res.body() = "Endpoint not found";
        res.prepare_payload();
    }
}


// Вспомогательные функции
std::string ExtractValue(const std::string& part) {
    size_t start = part.find("\r\n\r\n");
    if (start != std::string::npos) {
        return part.substr(start + 4, part.find("\r\n", start + 4) - (start + 4));
    }
    return "";
}

std::vector<char> ExtractFileData(const std::string& part) {
    size_t start = part.find("\r\n\r\n");
    if (start != std::string::npos) {
        return std::vector<char>(part.begin() + start + 4, part.end() - 2); // Убираем завершающий CRLF
    }
    return {};
}

void documentsEvantsInitalaizer(EvantSwitch& evantSwitch){
    evantSwitch.addEvant("/get-documents", Getdocuments);
    evantSwitch.addEvant("/upload-document", Savedocuments);
}