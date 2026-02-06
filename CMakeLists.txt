cmake_minimum_required(VERSION 3.16)
project(INF1015 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(INF1015
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    jeu.cpp
    jeu.h
    salle.cpp
    salle.h
    exceptions.h
    objetinteractif.cpp
    objetinteractif.h
    objetsimple.cpp
    objetsimple.h
    objetcle.cpp
    objetcle.h
    objetrevelateur.cpp
    objetrevelateur.h
)

target_link_libraries(INF1015 PRIVATE Qt6::Widgets)
