cmake_minimum_required(VERSION 3.19)
project(Projeto-Nicolas_Nathalia LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Projeto-Nicolas_Nathalia
    WIN32 MACOSX_BUNDLE
    main.cpp
    janelaprincipal.cpp
    janelaprincipal.h
    janelaprincipal.ui
    process.h
    memorymanager.h
    memorymanager.cpp
    scheduler.h
    scheduler.cpp
)

target_link_libraries(Projeto-Nicolas_Nathalia
    PRIVATE
        Qt::Core
        Qt::Widgets
)

include(GNUInstallDirs)

install(TARGETS Projeto-Nicolas_Nathalia
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Projeto-Nicolas_Nathalia
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
