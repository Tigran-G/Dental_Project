#include "../includes/dataBase.hpp"
#include "../includes/network.hpp"
#include "../includes/helperFunctions.hpp"
#include "../3rdParth/connectionPool.hpp"
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <thread>
EvantSwitch evantSwitch;

int main(){
    evantSwitchInitalaiz(evantSwitch);
    nlohmann::json config = getConfig();
    
    short serverPort         = config["serverPort"];

    PoolParams poolParams;
    poolParams.dataBaseHost = config["dataBaseHost"];
    poolParams.dataBaseLogin = config["dataBaseLogin"];
    poolParams.dataBaseName = config["dataBaseName"];
    poolParams.dataBasePassword = config["dataBasePassword"];
    poolParams.dataBasePort = config["dataBasePort"];
    poolParams.poolSize = 5;
    ConnectionPool connectionsPool(poolParams);
   
    std::cout << "Server connected to data base \n";

    boost::asio::io_context context;
    boost::asio::ip::tcp::acceptor acceptor(context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), serverPort));
   // DataBase db(conn);
    while(true){
        boost::asio::ip::tcp::socket socket(context);
        acceptor.accept(socket);
        std::thread(&session,std::move(socket),std::ref(connectionsPool)).detach();
    }
}