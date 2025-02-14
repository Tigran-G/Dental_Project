#include "DB_Finance.hpp"

DB_Finance::DB_Finance(sql::Connection* conn):connection(conn){};

    // // CRUD-методы
    // nlohmann::json AddPayment(const nlohmann::json& json);    // Добавление платежа
    // nlohmann::json GetPaymentById(const nlohmann::json& json); // Получение платежа по ID
    // nlohmann::json GetPaymentsByPatient(const nlohmann::json& json); // Платежи по пациенту
    // nlohmann::json GetPaymentsByCourse(const nlohmann::json& json); // Платежи по курсу лечения
    // nlohmann::json GetUnpaidBills();  // Получение всех неоплаченных счетов
    // nlohmann::json GetPartiallyPaidBills(); // Получение всех частично оплаченных счетов
    // nlohmann::json UpdatePaymentStatus(const nlohmann::json& json); // Обновление статуса платежа
    // nlohmann::json UpdatePaymentMethod(const nlohmann::json& json); // Обновление метода оплаты
    // nlohmann::json UpdatePaymentAmount(const nlohmann::json& json); // Обновление суммы платежа
    // nlohmann::json DeletePayment(const nlohmann::json& json); // Удаление платежа

    // // Методы финансовых расчетов
    // nlohmann::json GetPatientBalance(const nlohmann::json& json); // Баланс пациента (долги и оплаченные суммы)
    // nlohmann::json GetTotalClinicIncome(); // Общая выручка клиники
    // nlohmann::json GetUnpaidAmount(); // Общая сумма неоплаченных счетов
    // nlohmann::json GetTopDebtors(); // Топ пациентов по задолженности

    // // Методы аналитики
    // nlohmann::json GetDailyIncome(); // Доход клиники по дням
    // nlohmann::json GetPaymentMethodsStats(); // Статистика по методам оплаты
    // nlohmann::json GetPatientsWithDebts(); // Пациенты с долгами
    // nlohmann::json CheckPrepaymentForTreatment(const nlohmann::json& json); // Проверка предоплаты перед лечением

    // // Автоматизация
    // nlohmann::json AutoUpdatePaymentStatus(); // Автоматическое обновление статуса платежей
    // nlohmann::json GetOverduePayments(); // Получение просроченных платежей

/*
CREATE TABLE Finances (
  id INT AUTO_INCREMENT PRIMARY KEY,
  patient_id INT NOT NULL,
  course_id INT NOT NULL,
  amount DECIMAL(10,2) NOT NULL CHECK (amount > 0),
  status ENUM('Не оплачен', 'Оплачен', 'Частично оплачен') NOT NULL DEFAULT 'Не оплачен',
  date_paid DATE NULL,
  payment_method ENUM('Наличные', 'Карта', 'Страховка', 'Другое') NULL,
  note TEXT,
  FOREIGN KEY (course_id) REFERENCES Courses(id) ON DELETE CASCADE,
  FOREIGN KEY (patient_id) REFERENCES Patients(id) ON DELETE CASCADE
);
*/

nlohmann::json DB_Finance::AddPayment(const nlohmann::json& requestData){
    std::cout << " AddPayment in DB_Finance called \n";

    try {
        int patient_id = requestData["patient_id"];
        int course_id = requestData["course_id"];
        double amount = requestData["amount"];
        std::string status = requestData["status"];
        std::string date_paid = requestData["date_paid"];
        std::string payment_method = requestData["payment_method"];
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

nlohmann::json DB_Finance::GetPaymentById(const nlohmann::json& json){
    std::cout << " GetPaymentById in DB_Finance called \n";

    int id = 0;
    
    try {
        nlohmann::json answer;
        id = json["id"];
        
        auto pstmt = connection->prepareStatement(R"(
            SELECT * FROM Finances WHERE id = ?
        )");
        
        pstmt->setInt(1, id);  
        auto res = pstmt->executeQuery();

        if (res->next()) {
            answer["patient_id"] = res->getInt("patient_id");
            answer["course_id"] = res->getInt("course_id");
            answer["amount"] = res->getDouble("amount");
            answer["status"] = res->getString("status");
            answer["date_paid"] = res->getString("date_paid");
            answer["payment_method"] = res->getString("payment_method");
            answer["note"] = res->getString("note");
        }


       return {{"success", true}, {"answer", answer}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

nlohmann::json DB_Finance::GetPaymentsByPatient(const nlohmann::json& json){
    std::cout << "GetPaymentsByPatient in DB_Finance called \n";
    
    try{
        nlohmann::json answer = nlohmann::json::array();
        int pacient_id = json["pacient_id"];

        auto pstmt = connection->prepareStatement(R"(
            SELECT * FROM Finances WHERE patient_id = ?
        )");
        pstmt->setInt(1,pacient_id);

        auto res = pstmt->executeQuery();

        while (res->next()){
            nlohmann::json Payment;
            Payment["id"] = res->getInt("id");
            Payment["course_id"] = res->getInt("course_id");
            Payment["amount"] = res->getDouble("amount");
            Payment["status"] = res->getString("status");
            Payment["date_paid"] = res->getString("data_paid");
            Payment["payment_method"] = res->getString("payment_method");
            Payment["note"] = res->getString("note");

            answer.push_back(Payment);
        }

        return {{"success",true},{"Payments", answer}};
    } catch(const std::exception& e){
        return {{"error","Database error: " + std::string(e.what())}};
    }        
}

// nlohmann::json DB_Finance::GetPaymentsByCourse(const nlohmann::json& json){
//     std::cout << "GetPaymentsByCourse in Db_Finance called \n";

//     try{
//         nloh

//     }catch(){

//     }
// }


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
