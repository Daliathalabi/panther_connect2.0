cmake_minimum_required(VERSION 3.16)

project(PantherConnect LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(PantherConnect
    main.cpp
    mainwindow.cpp
    mainwindow.h
    loginpage.cpp
    loginpage.h
    datamanager.cpp
    datamanager.h
    models.h
    sga.h
    sga.cpp
    events
)

target_link_libraries(PantherConnect PRIVATE Qt6::Widgets)