#include "message.hpp"
#include <iomanip>
#include <sstream>
#include <iostream>

void Message::errorMessige(std::string message)
{
    std::cout << Message::getTimeByString() << " : " << "ERROR: " << message << std::endl;
}
void Message::warningMessige(std::string message)
{
    std::cout << Message::getTimeByString() << " : " << "WARNING: " << message << std::endl;
}
void Message::infoMessige(std::string message)
{
    
    std::cout << Message::getTimeByString() << " : " << "INFO: " << message << std::endl;
}
std::string Message::getTimeByString()
{
    std::time_t t = std::time(0);
    struct tm* now = std::localtime(&t);
    
    std::ostringstream oss;
    oss << std::put_time(now, "%Y:%d:%m:%S");
    
    return oss.str();
}

void Chackers::CheckAndExit(nlohmann::json &json, std::string fildName, std::string callBackName){
    if(!json.contains(fildName)){
        std::string errorText = callBackName + "  <" + fildName + ">  " + "notFound";
        Message::errorMessige(errorText);
        exit(-1);
    }
}
int Chackers::ParseIfExsistInt(nlohmann::json &json, std::string fieldName) {
    if (json.contains(fieldName)) {
        return json[fieldName].get<int>();
    } else {
        return 0;
    }
}





