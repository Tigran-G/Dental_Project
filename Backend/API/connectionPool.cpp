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

sql::Connection* ConnectionPool::getConnection(long thredId){
    mutex.lock();
    while(true){
        for(auto &connection:connections){
            if(connection.first == 0){
                connection.first = thredId;
                mutex.unlock();
                return connection.second;
            }
        }
    }
    return nullptr;
}

void ConnectionPool::returnConnection(long thredId){
    for(auto &connection:connections){
        if(connection.first == thredId){
            connection.first = 0;
        }
    } 
}