#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include "configParser.hpp"
#include "message.hpp"

ConfigValues ConfigParser::ParseMainConfigFail(){
    nlohmann::json config; 
    std::string mainConfigFailPath = "../configFiles/configs.json";
    
    
    std::ifstream mainConfigFile(mainConfigFailPath);
    if(!mainConfigFile.is_open()){
        std::cout << "Erorr can not open config File" << std::endl;
        exit(-1);
    }
    mainConfigFile >> config;
    mainConfigFile.close();

    if(!config.contains("dataBaseHost")){
        Message::errorMessige("In the config file, the parameter -dataBaseHost is missing.");
        exit(-1);
    }
    if(!config.contains("dataBasePort")){
        Message::errorMessige("In the config file, the parameter -dataBasePort is missing.");
        exit(-1);

    }
    if(!config.contains("dataBaseName")){
        Message::errorMessige("In the config file, the parameter -dataBaseName is missing.");
        exit(-1);
    }
    if(!config.contains("serverPort")){
        Message::errorMessige("In the config file, the parameter -serverPort is missing.");
        exit(-1);
    }
    if(!config.contains("dataBasePassword")){
        Message::errorMessige("In the config file, the parameter -dataBasePassword is missing.");
        exit(-1);
    }
    if(!config.contains("dataBaseLogin")){
        Message::errorMessige("In the config file, the parameter -dataBaseLogin is missing.");
        exit(-1);
    }
    if(!config.contains("connectionsPoolsCount")){
        Message::errorMessige("In the config file, the parameter -connectionsPoolsCount is missing.");
        exit(-1);
    }
    ConfigValues values;
    
    values.dataBaseHost = config["dataBaseHost"];
    values.dataBasePort = config["dataBasePort"];
    values.serverPort   = config["serverPort"];
    values.dataBaseName = config["dataBaseName"];
    values.dataBasePassword = config["dataBasePassword"];
    values.dataBaseLogin = config["dataBaseLogin"];
    values.connectionsPoolsCount = config["connectionsPoolsCount"];

    return values;

}