cmake_minimum_required(VERSION 3.16)
project(tradesocio_assignment VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" ON)
option(ENABLE_WARNINGS "Enable strict compile warnings" ON)
option(ENABLE_SANITIZERS "Enable address/undefined sanitizers (Debug, Clang/GCC)" OFF)

include_directories(include)

add_library(trading_core
    src/app/trading_service.cpp
    src/concurrency/async_processor.cpp
    src/orderbook/order_book.cpp
    src/orderbook/matching_engine.cpp
    src/pnl/pnl_engine.cpp
    src/io/parser.cpp
    src/io/printer.cpp
)

target_include_directories(trading_core PUBLIC include)

if(ENABLE_WARNINGS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(trading_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    elseif(MSVC)
        target_compile_options(trading_core PRIVATE /W4)
    endif()
endif()

if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(trading_core PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(trading_core PRIVATE -fsanitize=address,undefined)
endif()

add_executable(trading_app src/main.cpp)
target_link_libraries(trading_app PRIVATE trading_core)

if(BUILD_TESTING)
    enable_testing()

    add_executable(all_tests
        tests/unit/order_book_tests.cpp
        tests/unit/pnl_engine_tests.cpp
        tests/unit/trading_service_tests.cpp
        tests/unit/async_processor_tests.cpp
        tests/unit/parser_tests.cpp
        tests/unit/side_tests.cpp
        tests/integration/end_to_end_tests.cpp
        tests/test_main.cpp
    )
    target_link_libraries(all_tests PRIVATE trading_core)
    target_include_directories(all_tests PRIVATE tests)
    if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(all_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(all_tests PRIVATE -fsanitize=address,undefined)
    endif()
    add_test(NAME all_tests COMMAND all_tests)
endif()
