cmake_minimum_required(VERSION 3.19)
project(ResturantKitchenTrackerGUI LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(ResturantKitchenTrackerGUI
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    kitchenbridge.h
    kitchenbridge.cpp
)

target_link_libraries(ResturantKitchenTrackerGUI
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS ResturantKitchenTrackerGUI
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ResturantKitchenTrackerGUI
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
