cmake_minimum_required(VERSION 3.16)
project(fheroes2_pvp_protocol VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

function(configure_protocol_target target)
    target_include_directories(${target}
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
    )
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# Статическая библиотека для игрового клиента
add_library(fheroes2_pvp_protocol STATIC
    src/c_api.cpp
    src/protocol.cpp
)
configure_protocol_target(fheroes2_pvp_protocol)

# Динамическая библиотека с C-интерфейсом для .NET
option(FHEROES2_PVP_BUILD_SHARED "Build the shared library for P/Invoke" OFF)
if(FHEROES2_PVP_BUILD_SHARED)
    add_library(fheroes2_pvp_protocol_native SHARED src/c_api.cpp)
    configure_protocol_target(fheroes2_pvp_protocol_native)
    target_compile_definitions(fheroes2_pvp_protocol_native
                               PRIVATE FHEROES2_PVP_BUILD_SHARED)
    set_target_properties(fheroes2_pvp_protocol_native PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )
    if(UNIX AND NOT APPLE)
        target_link_options(fheroes2_pvp_protocol_native
                            PRIVATE -static-libstdc++ -static-libgcc)
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(fheroes2_pvp_protocol_test tests/main.cpp)
    target_link_libraries(fheroes2_pvp_protocol_test PRIVATE
                          fheroes2_pvp_protocol)
    configure_protocol_target(fheroes2_pvp_protocol_test)
    add_test(NAME ProtocolUnitTests COMMAND fheroes2_pvp_protocol_test)
endif()
