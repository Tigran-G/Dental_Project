#pragma once
#include <nlohmann/json.hpp>
#include <cppconn/connection.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>

class DB_Finance {
public:
    DB_Finance(sql::Connection*);

    // CRUD-методы
    nlohmann::json AddPayment(const nlohmann::json& json);    // Добавление платежа
    nlohmann::json GetPaymentById(const nlohmann::json& json); // Получение платежа по ID
    nlohmann::json GetPaymentsByPatient(const nlohmann::json& json); // Платежи по пациенту
    // nlohmann::json GetPaymentsByCourse(const nlohmann::json& json); // Платежи по курсу лечения
    // nlohmann::json GetUnpaidBills();  // Получение всех неоплаченных счетов
    // nlohmann::json GetPartiallyPaidBills(); // Получение всех частично оплаченных счетов
    // nlohmann::json UpdatePaymentStatus(const nlohmann::json& json); // Обновление статуса платежа
    // nlohmann::json UpdatePaymentMethod(const nlohmann::json& json); // Обновление метода оплаты
    // nlohmann::json UpdatePaymentAmount(const nlohmann::json& json); // Обновление суммы платежа
    // nlohmann::json DeletePayment(const nlohmann::json& json); // Удаление платежа

    // Методы финансовых расчетов
    nlohmann::json GetPatientBalance(const nlohmann::json& json); // Баланс пациента (долги и оплаченные суммы)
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

private:
    sql::Connection* connection;
};