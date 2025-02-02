#include "DB_Documents.hpp"



namespace bai = boost::archive::iterators;
template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Documents::DB_Documents(sql::Connection* conn):connection(conn){};


nlohmann::json DB_Documents::GetDocumentsInfo(const nlohmann::json& json, const int clinic_id) {
    std::cout << "Get Documents DB Backend\n" << json.dump(4);
    nlohmann::json answerJson;

    try {
        std::unique_ptr<sql::Statement> stmt(connection->createStatement());
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(R"(
            SELECT name, type, uploaded_at, file_data FROM Documents WHERE clinic_id = ?
        )"));
        pstmt->setInt(1, clinic_id);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());

        nlohmann::json documentsArray = nlohmann::json::array();

        while (res->next()) {
            nlohmann::json docJson;
            docJson["name"] = res->getString("name");
            docJson["type"] = res->getString("type");
            docJson["uploaded_at"] = res->getString("uploaded_at");

            // Чтение BLOB
            std::istream* blobStream = res->getBlob("file_data");
            std::string rawData((std::istreambuf_iterator<char>(*blobStream)), std::istreambuf_iterator<char>());

            // Кодирование в Base64
            using Base64EncodeIterator = bai::base64_from_binary<bai::transform_width<const char*, 6, 8>>;
            std::string base64Encoded(Base64EncodeIterator(rawData.c_str()), Base64EncodeIterator(rawData.c_str() + rawData.size()));

            while (base64Encoded.size() % 4 != 0) {
                base64Encoded += '=';
            }
            docJson["file_data"] = base64Encoded;

            // Логирование для отладки
            std::cout << "Документ: " << docJson["name"] << ", Base64 (start): " << base64Encoded.substr(0, 50) << std::endl;

            documentsArray.push_back(docJson);
        }


        answerJson["documents"] = documentsArray;
        answerJson["status"] = "success";

    } catch (const sql::SQLException &e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        answerJson["status"] = "error";
        answerJson["message"] = "Ошибка при получении данных.";
    }

    return answerJson;
}



nlohmann::json DB_Documents::SaveDocumentInfo(const std::string& name, const std::string& type, const std::string& clinic_id,
                                          const std::string& uploaded_by, const std::vector<char>& file_data) {
    std::cout << "SaveDocumentInfo function called." << std::endl;
    nlohmann::json response_json;

    try {
        // Подготовка SQL-запроса
        std::unique_ptr<sql::PreparedStatement> pstmt(
            connection->prepareStatement(
                "INSERT INTO Documents (name, type, file_data, clinic_id, uploaded_by) VALUES (?, ?, ?, ?, ?)"
            )
        );

        // Установка параметров
        pstmt->setString(1, name);                      // Поле "name"
        pstmt->setString(2, type);                      // Поле "type"

        // Преобразование векторных данных в поток
        std::istringstream blob_stream(std::string(file_data.begin(), file_data.end()));
        pstmt->setBlob(3, &blob_stream);               // Передача бинарных данных через поток

        pstmt->setInt(4, std::stoi(clinic_id));         // Преобразование clinic_id в int
        pstmt->setInt(5, std::stoi(uploaded_by));       // Преобразование uploaded_by в int

        // Выполнение запроса
        pstmt->executeUpdate();

        response_json["status"] = "success";
        response_json["message"] = "Document saved successfully.";
    } catch (const sql::SQLException &e) {
        std::cerr << "SQL Error: " << e.what() << std::endl;
        response_json["status"] = "error";
        response_json["message"] = "Database error occurred.";
    } catch (const std::exception &e) {
        std::cerr << "Error in SaveDocumentInfo: " << e.what() << std::endl;
        response_json["status"] = "error";
        response_json["message"] = "An error occurred while saving the document.";
    }

    std::cout << "Saved \n";
    return response_json;
}