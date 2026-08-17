cmake_minimum_required(VERSION 3.16)

project(wafer_defect_preprocessing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED COMPONENTS core imgcodecs imgproc)

add_executable(preprocessing src/main.cpp)
target_link_libraries(preprocessing PRIVATE ${OpenCV_LIBS})
