cmake_minimum_required(VERSION 3.15)
project(hyphoria)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable tests in bundled eventbus component when building from parent project
set(EVENTBUS_BUILD_TESTS OFF CACHE BOOL "Disable eventbus tests in parent build" FORCE)

# find_package(ZeroMQ REQUIRED)
find_package(abcmake 6.3.0 QUIET)

if(NOT abcmake_FOUND)
    # abcmake is not discovered, use the one in the repo
    list(APPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_LIST_DIR}/cmake)
    find_package(abcmake 6.3.0 REQUIRED)
endif()

add_component_set(REGISTER_ALL)
