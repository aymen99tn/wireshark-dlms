cmake_minimum_required(VERSION 3.5)
project(dlms VERSION 0.9.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

# Find Wireshark
pkg_check_modules(WIRESHARK REQUIRED wireshark)

# Find Gcrypt
pkg_check_modules(GCRYPT REQUIRED libgcrypt)

include_directories(include)
include_directories(${WIRESHARK_INCLUDE_DIRS})
include_directories(${GCRYPT_INCLUDE_DIRS})

# Add -fPIC for shared library
add_definitions(-fPIC)

# Source files
file(GLOB_RECURSE DISSECTOR_SOURCES "src/*.cpp")

# The C shim
set(DISSECTOR_SRC
    packet-dlms.c
    ${DISSECTOR_SOURCES}
)

add_library(dlms SHARED ${DISSECTOR_SRC})

target_link_libraries(dlms
    ${WIRESHARK_LIBRARIES}
    ${GCRYPT_LIBRARIES}
)

# Handle Wireshark version for installation path and code definitions
execute_process(
    COMMAND wireshark --version
    OUTPUT_VARIABLE WS_VERSION_STR
)
string(REGEX MATCH "([0-9]+)\\.([0-9]+)" WS_VERSION_MATCH "${WS_VERSION_STR}")
set(WS_VERSION_MAJOR ${CMAKE_MATCH_1})
set(WS_VERSION_MINOR ${CMAKE_MATCH_2})
set(WS_VERSION_ABI "${WS_VERSION_MAJOR}.${WS_VERSION_MINOR}")

if(NOT WS_VERSION_ABI)
    message(FATAL_ERROR "Could not determine Wireshark ABI version")
endif()

add_definitions(-DVERSION="${PROJECT_VERSION}")
add_definitions(-DWIRESHARK_VERSION_MAJOR=${WS_VERSION_MAJOR})
add_definitions(-DWIRESHARK_VERSION_MINOR=${WS_VERSION_MINOR})

# Ensure the plugin is a .so even on macOS/Windows
set_target_properties(dlms PROPERTIES PREFIX "" SUFFIX ".so")

# Installation path logic
if(NOT PLUGIN_INSTALL_DIR)
    if(APPLE)
        # Check for Homebrew path first
        if(EXISTS "/opt/homebrew/lib/wireshark/plugins/${WS_VERSION_ABI}/epan")
            set(PLUGIN_INSTALL_DIR "/opt/homebrew/lib/wireshark/plugins/${WS_VERSION_ABI}/epan")
        elseif(EXISTS "/usr/local/lib/wireshark/plugins/${WS_VERSION_ABI}/epan")
            set(PLUGIN_INSTALL_DIR "/usr/local/lib/wireshark/plugins/${WS_VERSION_ABI}/epan")
        else()
            # Default to the official App Bundle plugins path
            set(PLUGIN_INSTALL_DIR "/Applications/Wireshark.app/Contents/PlugIns/wireshark/${WS_VERSION_ABI}/epan")
        endif()
    else()
        # Default Linux installation path
        set(PLUGIN_INSTALL_DIR "/usr/lib/x86_64-linux-gnu/wireshark/plugins/${WS_VERSION_ABI}/epan")
    endif()
endif()

install(TARGETS dlms DESTINATION "${PLUGIN_INSTALL_DIR}")

message(STATUS "Wireshark ABI version: ${WS_VERSION_ABI}")
message(STATUS "Plugin will be installed to: ${PLUGIN_INSTALL_DIR}")
