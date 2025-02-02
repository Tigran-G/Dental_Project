#include "./dataBase.hpp"

namespace bai = boost::archive::iterators;
template <typename Tp>
using Uptr = std::unique_ptr<Tp>;


DataBase::DataBase(sql::Connection* conn) : DB_Documents(conn),
                                            DB_Patient(conn),
                                            DB_User(conn),
                                            DB_Authentication(conn),
                                            DB_Clinic(conn),
                                            DB_Appointments(conn),
                                            DB_Procedure(conn),
                                            DB_Course(conn),
                                            DB_Finance(conn),
                                            connection(conn) {}

// //current year and month in 202402 format
// int currentDate() {
//     std::time_t t = std::time(nullptr);
//     std::tm tm = *std::localtime(&t);
//     return (tm.tm_year + 1900) * 100 + (tm.tm_mon + 1);
// }

nlohmann::json DataBase::fetchTableData(sql::Connection* connection, const std::string& tableName, int date) {
    nlohmann::json resultJson = nlohmann::json::array();
    std::string query = "SELECT * FROM " + tableName + " WHERE date = ?";
    try {
        Uptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));
        pstmt->setInt(1, date);

        Uptr<sql::ResultSet> res(pstmt->executeQuery());
        while (res->next()) {
            nlohmann::json rowData;
            rowData["date"] = res->getString("date");
            rowData["note"] = res->getString("note");
            rowData["expense"] = res->getDouble("expense");
            resultJson.push_back(rowData);
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL Error in fetchTableData: " << e.what() << std::endl;
    }
    return resultJson;
}



// Database Connection Method
sql::Connection* connect(const std::string& login, const std::string& password, const std::string& databaseName) {
    try {
        Uptr<sql::mysql::MySQL_Driver> driver(sql::mysql::get_driver_instance());
        sql::Connection* connection = driver->connect("tcp://127.0.0.1:3306", "root", "Tiko5980!");
        connection->setSchema(databaseName);
        return connection;
    } catch (sql::SQLException& e) {
        std::cerr << "Connection Error: " << e.what() << std::endl;
        throw;
    }
}