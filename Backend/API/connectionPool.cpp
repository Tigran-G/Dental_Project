#include "connectionPool.hpp"
#include <mysql_driver.h>
//#include "message.hpp"

ConnectionPool::ConnectionPool(PoolParams params):connections(params.poolSize){
    sql::mysql::MySQL_Driver *driver(sql::mysql::get_driver_instance());
    std::string hostName = "tcp://" + params.dataBaseHost + ":" + params.dataBasePort;

    for(auto &connection:connections){
        connection.second = driver->connect(hostName, params.dataBaseLogin, params.dataBasePassword); 
        connection.second->setSchema(params.dataBaseName);
        connection.first = 0;
    }
}

sql::Connection* ConnectionPool::getConnection(long threadId) {
    std::unique_lock<std::mutex> lock(mutex);

    std::cout << "Waiting for free DB connection..." << std::endl;

        // Wait until a connection becomes available
    cond_var.wait(lock, [this] {
        return std::any_of(connections.begin(), connections.end(),
                        [](const auto& conn) { return conn.first == 0; });
    });
    std::cout << "DB connection acquired." << std::endl;

        // Find a free connection
    for (auto &connection : connections) {
        if (connection.first == 0) {
            connection.first = threadId;
            return connection.second;
        }
    }

        return nullptr; // Should never reach here
}

void ConnectionPool::returnConnection(long threadId) {
    std::unique_lock<std::mutex> lock(mutex);

    for (auto &connection : connections) {
        if (connection.first == threadId) {
            connection.first = 0;
            cond_var.notify_one(); // Notify a waiting thread that a connection is free
        }
    }
}

void ConnectionPool::switchDatabase(sql::Connection* conn, const std::string& dbName) {
    std::cout << "ConnectionPool::switchDatabase called with dbName = " << dbName << "\n";

    if (dbName.empty()) {
        std::cerr << "Error: dbName is empty. Cannot switch database.\n";
        return;
    }

    sql::Statement* stmt = conn->createStatement();
    stmt->execute("USE " + dbName);
    delete stmt;

    std::cout << "ConnectionPool::switchDatabase Ended\n";
}




std::string ConnectionPool::Get_dbName(int clinic_id) {
    std::cout << "Get_db_name called with clinic_id = " << clinic_id << "\n";
    try {
        // Получаем подключение
        std::thread::id threadId = std::this_thread::get_id();
        long threadIdAsLong = std::hash<std::thread::id>()(threadId);
        sql::Connection* connect = getConnection(threadIdAsLong);
        if (!connect) {
            std::cerr << "Error: No database connection available\n";
            return "";
        }

        // Готовим SQL-запрос
        std::unique_ptr<sql::PreparedStatement> pstmt(connect->prepareStatement(R"(
            SELECT db_name FROM clinic WHERE id = ?
        )"));
        pstmt->setInt(1, clinic_id);

        // Выполняем запрос
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        std::string db_name = "";
        if (res->next()) {
            db_name = res->getString("db_name");
        }

        // Проверяем, что получили результат
        if (db_name.empty()) {
            std::cerr << "Error: No db_name found for clinic_id = " << clinic_id << "\n";
        } else {
            std::cout << "Success: Found db_name = " << db_name << " for clinic_id = " << clinic_id << "\n";
        }

        // Возвращаем соединение в пул
        returnConnection(threadIdAsLong);
        std::cout << "Get_db_name Ended\n";

        return db_name;
    } catch (const sql::SQLException& e) {
        std::cerr << "SQL Exception: " << e.what() << "\n";
        return "";
    } catch (const std::exception& ex) {
        std::cerr << "Exception: " << ex.what() << "\n";
        return "";
    }
}

