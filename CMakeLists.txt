cmake_minimum_required(VERSION 3.16)
project(OrderSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 QUIET COMPONENTS Widgets Sql Test)
if(NOT Qt6_FOUND)
    find_package(Qt5 5.15 REQUIRED COMPONENTS Widgets Sql Test)
endif()

# Main application sources
file(GLOB_RECURSE APP_SOURCES
    main.cpp
    domain/*.cpp domain/*.h
    dal/*.cpp dal/*.h
    ui/*.cpp ui/*.h
)

add_executable(OrderSystem ${APP_SOURCES})

if(Qt6_FOUND)
    target_link_libraries(OrderSystem PRIVATE Qt6::Widgets Qt6::Sql)
else()
    target_link_libraries(OrderSystem PRIVATE Qt5::Widgets Qt5::Sql)
endif()

# Test target
enable_testing()
file(GLOB_RECURSE TEST_SOURCES
    tests/*.cpp tests/*.h
    domain/*.cpp domain/*.h
    dal/*.cpp dal/*.h
)
if(TEST_SOURCES)
    add_executable(TestOrderSystem ${TEST_SOURCES})
    if(Qt6_FOUND)
        target_link_libraries(TestOrderSystem PRIVATE Qt6::Test Qt6::Sql)
    else()
        target_link_libraries(TestOrderSystem PRIVATE Qt5::Test Qt5::Sql)
    endif()
    add_test(NAME OrderSystemTests COMMAND TestOrderSystem)
endif()
