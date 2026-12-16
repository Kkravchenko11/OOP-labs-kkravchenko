cmake_minimum_required(VERSION 3.21)
project(MystHeavenQt LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")
find_package(Qt6 6.8 REQUIRED COMPONENTS Quick Multimedia ShaderTools)
qt_standard_project_setup(REQUIRES 6.8)
qt_add_qml_module(GameMath STATIC
    URI MystHeaven.GameMath
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/MystHeaven/GameMath"
    SOURCES Bounds.h Bounds.cpp
)
target_link_libraries(GameMath PRIVATE Qt6::Qml)
option(MYSTHEAVEN_QML_TESTS "Build the Qt Quick test runner" OFF)
if(MYSTHEAVEN_QML_TESTS)
    find_package(Qt6 REQUIRED COMPONENTS QuickTest Test)
    enable_testing()
    qt_add_executable(WorldTests tests/WorldTests.cpp tests/WorldTests.h)
    target_link_libraries(WorldTests PRIVATE Qt6::Test Qt6::Qml GameMath)
    add_test(NAME WorldTests COMMAND WorldTests WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    if(WIN32)
        string(REPLACE ";" "\\;" test_path "$ENV{PATH}")
        set_tests_properties(WorldTests PROPERTIES ENVIRONMENT
            "PATH=$<TARGET_FILE_DIR:Qt6::Core>\\;${test_path}")
    endif()
    qt_add_executable(MystHeavenTests tests/quickTests.cpp)
    target_link_libraries(MystHeavenTests PRIVATE Qt6::QuickTest GameMathplugin)
endif()
file(GLOB CORE CONFIGURE_DEPENDS core/*.cpp core/*.h)
qt_add_executable(MystHeaven main.cpp CatalogEditor.h CatalogEditor.cpp GameInputFilter.cpp GameInputFilter.h NativeAudio.cpp NativeAudio.h AudioDirector.cpp AudioDirector.h GameBridge.cpp GameBridge.h ${CORE})
qt_add_qml_module(MystHeaven URI MystHeaven VERSION 1.0 QML_FILES
    Main.qml Encyclopedia.qml LivingSky.qml LocationEffects.qml ForestWind.qml SharpImage.qml ActionBursts.qml NearGround.qml Resident.qml)
qt_add_shaders(MystHeaven painted_fire
    PREFIX "/qt/qml/MystHeaven"
    FILES paintedfire.frag paintedsmoke.frag cathedralwater.frag forestwind.frag landmarks.frag detail.frag
)
target_include_directories(MystHeaven PRIVATE core)
target_link_libraries(MystHeaven PRIVATE Qt6::Quick Qt6::Multimedia GameMathplugin)
if(MSVC)
 target_compile_definitions(MystHeaven PRIVATE _CRT_SECURE_NO_WARNINGS)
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
