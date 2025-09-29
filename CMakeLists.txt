cmake_minimum_required(VERSION 3.20.0)

project(ClassNet)
set(CMAKE_CXX_STANDARD 11)

include_directories(${PROJECT_SOURCE_DIR}/ClassNet)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

aux_source_directory(${PROJECT_SOURCE_DIR}/ClassNet SRC_LIST)

add_executable(
    ClassNet
    ${SRC_LIST}
)


