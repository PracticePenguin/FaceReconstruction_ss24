# CMakeList.txt : CMake project for FaceReconstruction, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

set(CMAKE_CONFIGURATION_TYPES Debug Release CACHE TYPE INTERNAL FORCE)

project (FaceReconstruction)

# Options
set(LIBRARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../Libs CACHE PATH "Path to lib folder")
set(Eigen3_DIR ${LIBRARY_DIR}/Eigen/share/eigen3/cmake CACHE PATH "Path to installed Eigen")

#set c++ flags
set(CMAKE_CXX_STANDARD 14)
find_package(Eigen3 REQUIRED)

# Define header and source files
set(HEADERS
    Eigen.h
    SimpleMesh.h
    Volume.h
    Rasterization.h
    FaceReconstruction.h
)

set(SOURCES
    FaceReconstruction.cpp
    Volume.cpp
)


add_executable(FaceReconstruction ${HEADERS} ${SOURCES})
target_link_libraries(FaceReconstruction Eigen3::Eigen)

# TODO: Add tests and install targets if needed.
# Visual Studio properties
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT FaceReconstruction)
set_property(TARGET FaceReconstruction PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/)
