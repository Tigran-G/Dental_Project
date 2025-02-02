#pragma once
#include <cppconn/connection.h>
#include <mutex>
#include <vector>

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

public:
    std::vector<poolFild> connections;
    std::mutex mutex;
};