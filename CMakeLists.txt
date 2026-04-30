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
target_include_directories(OrderSystem PRIVATE ${CMAKE_SOURCE_DIR})

if(Qt6_FOUND)
    target_link_libraries(OrderSystem PRIVATE Qt6::Widgets Qt6::Sql)
else()
    target_link_libraries(OrderSystem PRIVATE Qt5::Widgets Qt5::Sql)
endif()

# Test target
enable_testing()
set(TEST_SOURCES
    tests/test_main.cpp
    tests/test_database.cpp
    tests/test_user.cpp
    tests/test_product.cpp
    tests/test_order.cpp
    tests/test_category.cpp
    tests/test_order_manager.cpp
    domain/admin.cpp domain/admin.h
    domain/category.cpp domain/category.h
    domain/customer.cpp domain/customer.h
    domain/order.cpp domain/order.h
    domain/order_item.cpp domain/order_item.h
    domain/order_manager.cpp domain/order_manager.h
    domain/order_status.h
    domain/product.cpp domain/product.h
    domain/user.cpp domain/user.h
    dal/category_repo.cpp dal/category_repo.h
    dal/database_manager.cpp dal/database_manager.h
    dal/order_repo.cpp dal/order_repo.h
    dal/product_repo.cpp dal/product_repo.h
    dal/seed_data.cpp dal/seed_data.h
    dal/user_repo.cpp dal/user_repo.h
)
if(TEST_SOURCES)
    add_executable(TestOrderSystem ${TEST_SOURCES})
    set_source_files_properties(
        tests/test_database.cpp
        tests/test_user.cpp
        tests/test_product.cpp
        tests/test_order.cpp
        tests/test_category.cpp
        tests/test_order_manager.cpp
        PROPERTIES HEADER_FILE_ONLY ON
    )
    target_include_directories(TestOrderSystem PRIVATE ${CMAKE_SOURCE_DIR})
    if(Qt6_FOUND)
        target_link_libraries(TestOrderSystem PRIVATE Qt6::Test Qt6::Sql)
    else()
        target_link_libraries(TestOrderSystem PRIVATE Qt5::Test Qt5::Sql)
    endif()
    add_test(NAME OrderSystemTests COMMAND TestOrderSystem)
endif()
