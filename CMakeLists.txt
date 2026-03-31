cmake_minimum_required(VERSION 3.5)
project(chat_observer)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../bin/${CMAKE_PROJECT_NAME})

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message("\n==========PROJECT INFO==========")
message("PROJECT NAME == ${CMAKE_PROJECT_NAME}")
message("SOURCE DIR == ${CMAKE_SOURCE_DIR}")
message("BUILD DIR == ${CMAKE_BINARY_DIR}")
message("RUNTIME DIR == ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message("================================\n")

find_package(Qt6 REQUIRED COMPONENTS Core Network)

file(GLOB protocol "protocol/*.h")

add_executable(${CMAKE_PROJECT_NAME} main.cpp
    "observer/observer.h" "observer/observer.cpp"
    "settings/settings.h" "settings/settings.cpp"
    ${protocol}
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE Qt6::Core Qt6::Network)

file(COPY ${CMAKE_SOURCE_DIR}/settings.json DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})