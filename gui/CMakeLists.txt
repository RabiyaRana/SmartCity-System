
cmake_minimum_required(VERSION 3.16)

project(CityGridGui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Re-use assignment code unchanged
add_executable(citygrid_gui
    main.cpp
    MainWindow.cpp
    MainWindow.h
    ../engine/CityGrid.cpp
)

target_include_directories(citygrid_gui PRIVATE
    ../core
    ../index
    ../engine
)

target_link_libraries(citygrid_gui PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
)
