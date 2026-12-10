cmake_minimum_required(VERSION 3.21)
project(MystHeavenQt LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")
find_package(Qt6 6.8 REQUIRED COMPONENTS Quick Multimedia)
qt_standard_project_setup(REQUIRES 6.8)
file(GLOB CORE CONFIGURE_DEPENDS core/*.cpp core/*.h)
qt_add_executable(MystHeaven main.cpp GameBridge.cpp GameBridge.h ${CORE})
qt_add_qml_module(MystHeaven URI MystHeaven VERSION 1.0 QML_FILES Main.qml)
target_include_directories(MystHeaven PRIVATE core)
target_link_libraries(MystHeaven PRIVATE Qt6::Quick Qt6::Multimedia)
if(MSVC)
 target_compile_options(MystHeaven PRIVATE /utf-8)
endif()
add_custom_command(TARGET MystHeaven POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:MystHeaven>/assets" COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:MystHeaven>/data" COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/data/items.txt" "${CMAKE_CURRENT_SOURCE_DIR}/data/mystheaven.txt" "$<TARGET_FILE_DIR:MystHeaven>/data")
if(WIN32)
    add_custom_command(TARGET MystHeaven POST_BUILD
        COMMAND "C:/Qt/6.12.1/msvc2022_64/bin/windeployqt.exe"
            --qmldir "${CMAKE_CURRENT_SOURCE_DIR}"
            "$<TARGET_FILE:MystHeaven>"
        VERBATIM
    )
endif()