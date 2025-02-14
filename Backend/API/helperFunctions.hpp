#include "evantSwitch.hpp"

#include "../Evants/Evants_HPP/userTable.hpp"
#include "../Evants/Evants_HPP/document.hpp"
#include "../Evants/Evants_HPP/patients.hpp"
#include "../Evants/Evants_HPP/appointments.hpp"
#include "../Evants/Evants_HPP/procedures.hpp"
#include "../Evants/Evants_HPP/doctor.hpp"
#include "../Evants/Evants_HPP/course.hpp"
#include "../Evants/Evants_HPP/account_create.hpp"
#include "../Evants/Evants_HPP/inventory.hpp"

#include <boost/beast/http/status.hpp>
#include <nlohmann/json_fwd.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/asio.hpp>
#include <boost/beast/http/verb.hpp>
#include <fstream>




void evantSwitchInitalaiz(EvantSwitch& evantsMap);

nlohmann::json getConfig();
sql::Connection* connect(std::string, std::string, std::string, std::string, std::string);