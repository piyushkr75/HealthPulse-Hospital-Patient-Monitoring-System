cmake_minimum_required(VERSION 3.16)

project(MediWatch VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

add_executable(MediWatch
    main.cpp

    mainwindow.h
    mainwindow.cpp
    mainwindow.ui

    Patient.h
    Patient.cpp

    PatientManager.h
    PatientManager.cpp

    Sensor.h
    Sensor.cpp

    VitalGenerator.h
    VitalGenerator.cpp

    VitalCardWidget.h
    VitalCardWidget.cpp

    VitalChartWidget.h
    VitalChartWidget.cpp

    AlertManager.h
    AlertManager.cpp

    Logger.h
    Logger.cpp

    Database.h
    Database.cpp

    AppController.h
    AppController.cpp

    ThemeManager.h
    ThemeManager.cpp

    resources.qrc
)

target_link_libraries(MediWatch
    PRIVATE
    Qt6::Widgets
    Qt6::Charts
)

if(WIN32)
    set_target_properties(MediWatch PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()