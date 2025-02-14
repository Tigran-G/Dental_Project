#include "./network.hpp"
#include "./evantSwitch.hpp"
#include <boost/beast/http/status.hpp>
#include <iostream>

#include <nlohmann/json_fwd.hpp>
#include <exception>

extern EvantSwitch evantSwitch;

namespace beast = boost::beast;             // from <boost/beast.hpp>
namespace http = beast::http;               // from <boost/beast/http.hpp>
namespace net = boost::asio;                // from <boost/asio.hpp>
using tcp = net::ip::tcp; 
void session(boost::asio::ip::tcp::socket socket, ConnectionPool& connectionsPool) {
   try {
      boost::beast::flat_buffer buffer;
      boost::beast::http::request<boost::beast::http::string_body> req;
      boost::beast::http::read(socket, buffer, req);

      std::cout << "session" << " ThreadId = " << std::this_thread::get_id() << std::endl;

      boost::beast::http::response<boost::beast::http::string_body> res;
      res.set(boost::beast::http::field::access_control_allow_origin, "*");
      res.set(boost::beast::http::field::access_control_allow_methods, "POST, GET, OPTIONS");
      res.set(boost::beast::http::field::access_control_allow_headers, "Content-Type");

      if (req.method() == boost::beast::http::verb::options) {
         res.result(boost::beast::http::status::no_content);
         res.content_length(0);
      } else {
         FunctionPtr handler = evantSwitch.getEvantHendler(req);
         std::string target = std::string(req.target());
         std::string cleanTarget = evantSwitch.getCleanTarget(target);

         nlohmann::json json;
         try {
            json = nlohmann::json::parse(req.body());
         } catch (const nlohmann::json::exception& e) {
            std::cerr << "JSON Parsing Error: " << e.what() << std::endl;
            res.result(boost::beast::http::status::bad_request);
            res.body() = R"({"error": "Invalid JSON format."})";
            res.content_length(res.body().size()); // Указываем длину тела ответа
            http::write(socket, res);
            return;
         }

         if (handler != nullptr) {
            std::thread::id threadId = std::this_thread::get_id();
            long threadIdAsLong = std::hash<std::thread::id>()(threadId);

            std::shared_ptr<sql::Connection> conn(
                connectionsPool.getConnection(threadIdAsLong),
                [&connectionsPool, threadIdAsLong](sql::Connection* conn) {
                    if (conn) {
                        connectionsPool.returnConnection(threadIdAsLong);
                    }
                }
            );

            if (!conn) {
               res.result(boost::beast::http::status::internal_server_error);
               res.body() = R"({"error": "Database connection unavailable."})";
               res.content_length(res.body().size());
               http::write(socket, res);
               return;
            }

            

            if (cleanTarget == "/login") {
                  connectionsPool.switchDatabase(conn.get(), "Auth");
            } else {
               if (!json.contains("clinic_id") || !json["clinic_id"].is_number_integer()) {
                  std::cerr << "Error: 'clinic_id' field is missing or invalid." << std::endl;
                  res.result(boost::beast::http::status::bad_request);
                  res.body() = R"({"error": "Invalid or missing 'clinic_id' field."})";
                  res.content_length(res.body().size());
                  http::write(socket, res);
                  return;
               }

               int clinic_id = json["clinic_id"].get<int>();
               if(clinic_id == 77){
                  std::cout << "77 na " << req.target() << "en\n";
               }
               connectionsPool.switchDatabase(conn.get(), connectionsPool.Get_dbName(clinic_id));
            }


            DataBase db(conn.get());
            handler(req, res, db);
            connectionsPool.returnConnection(threadIdAsLong);
         }
      }

      res.content_length(res.body().size()); // Указываем длину тела перед отправкой
      http::write(socket, res);
      socket.close();

   } catch (const std::exception& ex) {
      std::thread::id threadId = std::this_thread::get_id();
      long threadIdAsLong = std::hash<std::thread::id>()(threadId);
      std::cerr << "Exception caught: " << ex.what() << std::endl; // Логируем исключение
      connectionsPool.returnConnection(threadIdAsLong);
      socket.close();
   } catch (...) {
      std::thread::id threadId = std::this_thread::get_id();
      long threadIdAsLong = std::hash<std::thread::id>()(threadId);
      std::cerr << "Unknown exception caught!" << std::endl;
      connectionsPool.returnConnection(threadIdAsLong);
      socket.close();
   }
}