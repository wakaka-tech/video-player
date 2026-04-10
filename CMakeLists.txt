cmake_minimum_required(VERSION 3.19)
project(VideoPlayer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Multimedia MultimediaWidgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
qt_standard_project_setup()

qt_add_executable(VideoPlayer
    WIN32 MACOSX_BUNDLE
    main.cpp
    videoplayer.cpp
    videoplayer.h
    videoplayer.ui

    res.qrc
)

target_link_libraries(VideoPlayer
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Multimedia
             Qt::MultimediaWidgets
)

include(GNUInstallDirs)

install(TARGETS VideoPlayer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET VideoPlayer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
