#include "DB_Finance.hpp"

DB_Finance::DB_Finance(sql::Connection* conn):connection(conn){};



nlohmann::json DB_Finance::AddPayment(const nlohmann::json& requestData){
    std::cout << " AddPayment in DB_Finance called \n";

    try {
        int patient_id = requestData["patient_id"];
        int course_id = requestData["course_id"];
        double amount = requestData["amount"];
        std::string status = requestData["status"];
        std::string payment_method = requestData["payment_method"];
        std::string date_paid = requestData["date_paid"];
        std::string note = requestData["note"];

        auto pstmt = connection->prepareStatement(R"(
            INSERT INTO Finances (patient_id, course_id, amount, status, date_paid, payment_method, note)
            VALUES (?, ?, ?, ?, ?, ?, ?)
        )");
        pstmt->setInt(1, patient_id);
        pstmt->setInt(2, course_id);
        pstmt->setDouble(3, amount);
        pstmt->setString(4, status);
        pstmt->setString(5, date_paid);
        pstmt->setString(6, payment_method);
        pstmt->setString(7, note);
        pstmt->executeUpdate();

        return {{"success", true}, {"message", "Payment added successfully"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

nlohmann::json DB_Finance::GetPatientBalance(const nlohmann::json& json){
    std::cout << " GetPatientBalance in DB_Finance called \n";

    int patient_id = json["patient_id"];
    
    try {
        auto pstmt = connection->prepareStatement(R"(
            SELECT SUM(amount) AS total_paid FROM Finances WHERE patient_id = ? AND status = 'paid'
        )");
        pstmt->setInt(1, patient_id);
        auto res = pstmt->executeQuery();

        double total_paid = 0.0;
        if (res->next()) {
            total_paid = res->getDouble("total_paid");
        }

        auto pstmt2 = connection->prepareStatement(R"(
            SELECT SUM(amount) AS total_due FROM Finances WHERE patient_id = ? AND status = 'Не оплачен'
        )");
        pstmt2->setInt(1, patient_id);
        auto res2 = pstmt2->executeQuery();

        double total_due = 0.0;
        if (res2->next()) {
            total_due = res2->getDouble("total_due");
        }

        return {{"success", true}, {"total_paid", total_paid}, {"total_due", total_due}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}
