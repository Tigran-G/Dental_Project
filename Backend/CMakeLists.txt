cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(MyProject)



set(SOURCES    
    ./DataBase/dataBase.cpp
    ./DataBase/DB_Appointments.cpp
    ./DataBase/DB_Authentication.cpp
    ./DataBase/DB_Clinic.cpp
    ./DataBase/DB_Course.cpp
    ./DataBase/DB_Documents.cpp
    ./DataBase/DB_Finance.cpp
    ./DataBase/DB_Patient.cpp
    ./DataBase/DB_Procedure.cpp
    ./DataBase/DB_User.cpp
    ./DataBase/DB_Inventory.cpp

    ./API/evantSwitch.cpp
    ./API/helperFunctions.cpp
    ./API/main.cpp
    ./API/network.cpp
    ./API/connectionPool.cpp
    
    ./Evants/Evants_CPP/userTables.cpp
    ./Evants/Evants_CPP/document.cpp
    ./Evants/Evants_CPP/doctor.cpp
    ./Evants/Evants_CPP/patients.cpp
    ./Evants/Evants_CPP/appointments.cpp
    ./Evants/Evants_CPP/procedures.cpp
    ./Evants/Evants_CPP/course.cpp
    ./Evants/Evants_CPP/account_create.cpp
    ./Evants/Evants_CPP/inventory.cpp
)

add_executable(MyExecutable ${SOURCES})

set(MYSQL_LIB /usr/lib/x86_64-linux-gnu/libmysqlcppconn.so)

find_package(Boost REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})

target_link_libraries(MyExecutable mysqlcppconn)