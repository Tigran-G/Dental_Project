#include "DB_Inventory.hpp"

template <typename Tp>
using Uptr = std::unique_ptr<Tp>;

DB_Inventory::DB_Inventory(sql::Connection* conn): connection(conn) {}

// 📌 Функция для записи в `Inventory_Log`
void DB_Inventory::LogInventoryChange(int item_id, const std::string& action, int quantity, int user_id) {
    try {
        auto pstmt = connection->prepareStatement(
            "INSERT INTO Inventory_Log (item_id, action, quantity, user_id, timestamp) VALUES (?, ?, ?, ?, NOW())"
        );
        pstmt->setInt(1, item_id);
        pstmt->setString(2, action);
        pstmt->setInt(3, quantity);
        pstmt->setInt(4, user_id);
        pstmt->executeUpdate();
    } catch (const sql::SQLException& e) {
        std::cerr << "Failed to log inventory change: " << e.what() << std::endl;
    }
}

// ✅ Добавление нового товара (только админ)
nlohmann::json DB_Inventory::AddItem_Inventory(const nlohmann::json& json) {
    std::cout << "AddItem_Inventory in DB_Inventory called\n";
    
    try {
        std::string name = json["name"];
        int quantity = json["quantity"];
        std::string status = json["status"];
        int admin_id = json["user_id"];

        auto pstmt = connection->prepareStatement(
            "INSERT INTO Inventory (name, quantity, status , user_id) VALUES (?, ?, ?, ?)"
        );
        pstmt->setString(1, name);
        pstmt->setInt(2, quantity);
        pstmt->setString(3, status);
        pstmt->setInt(4, admin_id);
        pstmt->executeUpdate();

        // Получаем ID добавленного товара
        std::unique_ptr<sql::Statement> stmt(connection->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT LAST_INSERT_ID();"));

        int item_id = res->next() ? res->getInt(1) : -1;


        // Логируем действие
        LogInventoryChange(item_id, "ADD", quantity, admin_id);

        return {{"success", true}, {"message", "Item added successfully"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Обновление товара (только админ)
nlohmann::json DB_Inventory::UpdateItem_Inventory(const nlohmann::json& json) {
    std::cout << "UpdateItem_Inventory in DB_Inventory called\n";

    try {
        int id = json["id"];
        std::string name = json["name"];
        int quantity = json["quantity"];
        std::string status = json["status"];
        int admin_id = json["user_id"];

        auto pstmt = connection->prepareStatement(
            "UPDATE Inventory SET name = ?, quantity = ?, status = ? WHERE id = ?"
        );
        pstmt->setString(1, name);
        pstmt->setInt(2, quantity);
        pstmt->setString(3, status);
        pstmt->setInt(4, id);
        pstmt->executeUpdate();

        // Логируем действие
        LogInventoryChange(id, "UPDATE", quantity, admin_id);

        return {{"success", true}, {"message", "Item updated successfully"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Удаление товара (только админ)
nlohmann::json DB_Inventory::DeleteItem_Inventory(const nlohmann::json& json) {
    std::cout << "DeleteItem_Inventory in DB_Inventory called\n";

    try {
        int id = json["id"];
        int admin_id = json["user_id"];

        auto pstmt = connection->prepareStatement("DELETE FROM Inventory WHERE id = ?");
        pstmt->setInt(1, id);
        pstmt->executeUpdate();

        // Логируем действие
        LogInventoryChange(id, "DELETE", 0, admin_id);

        return {{"success", true}, {"message", "Item deleted successfully"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Получение всех товаров
nlohmann::json DB_Inventory::GetAllItems_Inventory(const nlohmann::json& json) {
    std::cout << "GetAllItems_Inventory in DB_Inventory called\n";

    try {
        auto pstmt = connection->prepareStatement("SELECT * FROM Inventory");
        auto res = pstmt->executeQuery();

        nlohmann::json items = nlohmann::json::array();
        while (res->next()) {
            items.push_back({
                {"id", res->getInt("id")},
                {"name", res->getString("name")},
                {"quantity", res->getInt("quantity")},
                {"status", res->getString("status")}
            });
        }

        return {{"success", true}, {"items", items}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Получение товара по ID
nlohmann::json DB_Inventory::GetItemById_Inventory(const nlohmann::json& json) {
    std::cout << "GetItemById_Inventory in DB_Inventory called\n";

    try {
        int id = json["id"];

        auto pstmt = connection->prepareStatement("SELECT * FROM Inventory WHERE id = ?");
        pstmt->setInt(1, id);
        auto res = pstmt->executeQuery();

        if (res->next()) {
            return {
                {"success", true},
                {"item", {
                    {"id", res->getInt("id")},
                    {"name", res->getString("name")},
                    {"quantity", res->getInt("quantity")},
                    {"status", res->getString("status")}
                }}
            };
        }

        return {{"error", "Item not found"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Увеличение количества товара
nlohmann::json DB_Inventory::IncreaseStock_Inventory(const nlohmann::json& json) {
    std::cout << "IncreaseStock_Inventory in DB_Inventory called\n";

    try {
        int id = json["id"];
        int quantity = json["quantity"];
        int user_id = json.contains("user_id") ? json["user_id"] : json["doctor_id"];

        auto pstmt = connection->prepareStatement(
            "UPDATE Inventory SET quantity = quantity + ? WHERE id = ?"
        );
        pstmt->setInt(1, quantity);
        pstmt->setInt(2, id);
        pstmt->executeUpdate();

        // Логируем действие
        LogInventoryChange(id, "INCREASE", quantity, user_id);

        return {{"success", true}, {"message", "Stock increased"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Уменьшение количества товара
nlohmann::json DB_Inventory::DecreaseStock_Inventory(const nlohmann::json& json) {
    std::cout << "DecreaseStock_Inventory in DB_Inventory called\n";

    try {
        int id = json["id"];
        int quantity = json["quantity"];
        int user_id = json.contains("user_id") ? json["user_id"] : json["doctor_id"];

        auto pstmt = connection->prepareStatement(
            "UPDATE Inventory SET quantity = quantity - ? WHERE id = ?"
        );
        pstmt->setInt(1, quantity);
        pstmt->setInt(2, id);
        pstmt->executeUpdate();

        // Логируем действие
        LogInventoryChange(id, "DECREASE", quantity, user_id);

        return {{"success", true}, {"message", "Stock decreased"}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}
// ✅ Получение товаров с низким остатком
nlohmann::json DB_Inventory::GetLowStockItems_Inventory(const nlohmann::json& json) {
    std::cout << "GetLowStockItems_Inventory in DB_Inventory called\n";

    try {
        int threshold = json["threshold"]; // Пороговое значение количества

        auto pstmt = connection->prepareStatement(
            "SELECT * FROM Inventory WHERE quantity <= ?"
        );
        pstmt->setInt(1, threshold);
        auto res = pstmt->executeQuery();

        nlohmann::json items = nlohmann::json::array();
        while (res->next()) {
            items.push_back({
                {"id", res->getInt("id")},
                {"name", res->getString("name")},
                {"quantity", res->getInt("quantity")},
                {"status", res->getString("status")}
            });
        }

        return {{"success", true}, {"low_stock_items", items}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}

// ✅ Получение истории изменений
nlohmann::json DB_Inventory::GetHistory_Inventory(const nlohmann::json& json) {
    std::cout << "GetHistory_Inventory in DB_Inventory called\n";

    try {
        auto pstmt = connection->prepareStatement(
            "SELECT * FROM Inventory_Log ORDER BY timestamp DESC"
        );
        auto res = pstmt->executeQuery();

        nlohmann::json history = nlohmann::json::array();
        while (res->next()) {
            history.push_back({
                {"log_id", res->getInt("log_id")},
                {"item_id", res->getInt("item_id")},
                {"action", res->getString("action")},
                {"quantity", res->getInt("quantity")},
                {"user_id", res->getInt("user_id")},
                {"timestamp", res->getString("timestamp")}
            });
        }

        return {{"success", true}, {"history", history}};
    } catch (const sql::SQLException& e) {
        return {{"error", "Database error: " + std::string(e.what())}};
    }
}