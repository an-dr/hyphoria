cmake_minimum_required(VERSION 3.15)
project(zpp_bits VERSION 4.5.1)

find_package(abcmake 6.3.0 REQUIRED)

add_component(${PROJECT_NAME} INTERFACE 
              INCLUDE_DIR ${CMAKE_CURRENT_LIST_DIR}/zpp_bits-4.5.1)
