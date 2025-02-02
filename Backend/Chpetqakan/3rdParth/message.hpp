#pragma once
#include <string>
#include <ctime>
#include <nlohmann/json.hpp>
#include "exceptions.hpp"
class Message{
public:
    static void errorMessige(std::string message);
    static void warningMessige(std::string message);
    static void infoMessige(std::string message);
private:
  static  std::string getTimeByString();
};

class Chackers{
public:
  static void CheckAndExit(nlohmann::json &json, std::string fildName, std::string callBackName);
  static int ParseIfExsistInt(nlohmann::json &json, std::string fildName);

template <typename T>
  static T ParseOrThrow(nlohmann::json &json, const std::string& fieldName, const std::string& callBackName) {
    if (!json.contains(fieldName)) {
        std::string errorText = callBackName + " <" + fieldName + "> notFound";
        Message::errorMessige(errorText);
        throw ParseJsonException(errorText);
    } else {
        try {
            return json[fieldName].get<T>();
        } catch (const std::exception& e) {
            
            std::string redText = "\033[31m" + fieldName + "\033[0m"; // Код для красного цвета
            std::string errorText = "Failed to parse " + redText + " as " + typeid(T).name() + ": " + e.what();
            Message::errorMessige(errorText);
            throw ParseJsonException(errorText);
        }
    }
}

template <typename _Tp>
static _Tp ParseIfExist(nlohmann::json &json, const std::string &fieldName,_Tp defaultValue = _Tp()) {
    if (json.contains(fieldName)) {        
        try {
            return json[fieldName].get<_Tp>();
        } catch (const std::exception& e) {
             return _Tp();
        }
    }
    return _Tp();   
}
};
