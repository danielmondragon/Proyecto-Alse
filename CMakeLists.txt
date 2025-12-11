cmake_minimum_required(VERSION 3.16)
project(RestaurantReservation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick Sql)

qt_add_executable(appRestaurant
    main.cpp
    reservation.cpp
    databasemanager.cpp
    reservationmodel.cpp
    resources.qrc
)

target_include_directories(appRestaurant PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(appRestaurant PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Sql)

# Put QML files next to executable in build so Qt Creator runs it smoothly
set_target_properties(appRestaurant PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/run"
)