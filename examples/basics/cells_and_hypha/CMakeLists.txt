cmake_minimum_required(VERSION 3.15)
project(example-basics-cells_and_hypha)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(REPO_ROOT ${CMAKE_CURRENT_LIST_DIR}/../../..)

list(APPEND CMAKE_PREFIX_PATH ${REPO_ROOT}/cmake)
find_package(abcmake REQUIRED)

add_main_component(${PROJECT_NAME})
target_link_components(${PROJECT_NAME} PATH ${REPO_ROOT} NAME hyphoria-core)
