cmake_minimum_required(VERSION 3.16)
project(fheroes2_pvp_protocol VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(fheroes2_pvp_protocol STATIC
    src/protocol.cpp
)

target_include_directories(fheroes2_pvp_protocol
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if(MSVC)
    target_compile_options(fheroes2_pvp_protocol PRIVATE /W4)
else()
    target_compile_options(fheroes2_pvp_protocol PRIVATE -Wall -Wextra
                           -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(fheroes2_pvp_protocol_test tests/main.cpp)
    target_link_libraries(fheroes2_pvp_protocol_test PRIVATE
                          fheroes2_pvp_protocol)
    add_test(NAME ProtocolUnitTests COMMAND fheroes2_pvp_protocol_test)
endif()
