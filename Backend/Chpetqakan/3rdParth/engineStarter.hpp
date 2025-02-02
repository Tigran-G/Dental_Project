#pragma once
#include "../3rdParth/connectionPool.hpp"
#include "evantSwitch.hpp"
class EngineStarter{
public:
    static void runSession(boost::asio::ip::tcp::socket socket, ConnectionPool *connectionsPool);
    static void evantSwitchInitalaizer(EvantSwitch& evants);
};