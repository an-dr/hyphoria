cmake_minimum_required(VERSION 3.15)
project(hyphoria-core)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(REPO_ROOT ${CMAKE_CURRENT_LIST_DIR}/../..)
list(APPEND CMAKE_PREFIX_PATH ${REPO_ROOT}/cmake)

find_package(abcmake 6.3.0 REQUIRED)

add_component(${PROJECT_NAME} INTERFACE)
