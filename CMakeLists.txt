cmake_minimum_required(VERSION 3.16)
project(color_mask_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenCV REQUIRED)


include_directories(${CMAKE_SOURCE_DIR}/src)


add_executable(color_mask_demo
    src/main.cpp
    src/app/color_mask_demo.cpp
    src/algorithm/contour_detection.cpp
)

target_link_libraries(color_mask_demo PRIVATE ${OpenCV_LIBS})