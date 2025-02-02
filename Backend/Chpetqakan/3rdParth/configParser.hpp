#pragma once
#include <string>
struct ConfigValues{
    std::string dataBaseHost;
    std::string dataBasePort;
    std::string dataBaseName;
    std::string dataBasePassword;
    std::string dataBaseLogin;
    short serverPort;
    int connectionsPoolsCount;

};
class ConfigParser{
public:
    static ConfigValues ParseMainConfigFail();
};