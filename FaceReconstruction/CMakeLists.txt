# CMakeList.txt : CMake project for FaceReconstruction, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("FaceReconstruction")


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET FaceReconstruction PROPERTY CXX_STANDARD 20)
endif()

# Options
set(LIBRARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../Libs CACHE PATH "Path to lib folder")
set(Eigen3_DIR ${LIBRARY_DIR}/Eigen/share/eigen3/cmake CACHE PATH "Path to installed Eigen")

#set c++ flags
find_package(Eigen3 REQUIRED)

# Define header and source files
set(HEADERS
    Eigen.h
    SimpleMesh.h
    Volume.h
)

set(SOURCES
    FaceReconstruction.cpp
)

add_executable(exercise_3 ${HEADERS} ${SOURCES})
target_link_libraries(FaceReconstruction Eigen3::Eigen)

# TODO: Add tests and install targets if needed.
