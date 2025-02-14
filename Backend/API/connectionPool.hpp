#pragma once
#include <cppconn/connection.h>
#include <mutex>
#include <vector>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <ctime>
#include <thread>
#include <condition_variable>

struct PoolParams{
    std::string dataBaseHost;
    std::string dataBasePort;
    std::string dataBaseName; 
    std::string dataBasePassword;
    std::string dataBaseLogin;
    int poolSize;
};

using poolFild = std::pair<long,sql::Connection*>;

class ConnectionPool{
public:
    
    ConnectionPool(PoolParams params);
    sql::Connection* getConnection(long thredId);
    void returnConnection(long thredId);
    void switchDatabase(sql::Connection* conn, const std::string& dbName);
    std::string Get_dbName(int clinic_id);

public:
    std::vector<poolFild> connections;
    std::mutex mutex;
    std::condition_variable cond_var;
};