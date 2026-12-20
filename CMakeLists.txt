
cmake_minimum_required(VERSION 3.22)
project(hmidev VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

find_path(LIBMODBUS_INCLUDE_DIR modbus.h PATH_SUFFIXES modbus)
find_library(LIBMODBUS_LIBRARY NAMES modbus)

add_executable(hmidev
        main.cpp
        modbusConnection.h
        modbusConnection.cpp
        MainUI.h
        MainUI.cpp
        ModbusRTU_UI.h
        ModbusRTU_UI.cpp
        modbusConnectionTCP.h
        modbusConnectionTCP.cpp
        ModbusTCP_UI.h
        ModbusTCP_UI.cpp
        PerformanceAnalytics.cpp
        PerformanceAnalytics.h
)

target_link_libraries(hmidev PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        ${LIBMODBUS_LIBRARY}
)

target_include_directories(hmidev PRIVATE ${LIBMODBUS_INCLUDE_DIR})
