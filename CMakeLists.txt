cmake_minimum_required(VERSION 3.16)
project(RentTech)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cppProject
    src/main.cpp
    src/Asset.cpp
    src/PowerTool.cpp
    src/ITEquipment.cpp
    src/FileManager.cpp
    src/Client.cpp
    src/RentalManager.cpp
    src/ReportGenerator.cpp
    src/Menu.cpp
)

target_include_directories(cppProject PRIVATE include)
