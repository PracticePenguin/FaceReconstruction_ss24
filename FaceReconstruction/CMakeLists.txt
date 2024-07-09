# CMakeList.txt : CMake project for FaceReconstruction, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

#set(CMAKE_CONFIGURATION_TYPES Debug Release CACHE TYPE INTERNAL FORCE)

project (FaceReconstruction)



# Options
set(LIBRARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../Libs CACHE PATH "Path to lib folder")
set(Eigen3_DIR ${LIBRARY_DIR}/Eigen/share/eigen3/cmake CACHE PATH "Path to installed Eigen")
#set(OpenCV_DIR ${LIBRARY_DIR}/CV2/lib/cmake/opencv4 CACHE PATH "Path to installed cv2")
#set(HDF5_DIR ${LIBRARY_DIR}/hdf5/HDF5-1.14.4.2-Darwin/HDF_Group/HDF5/1.14.4.2/cmake CACHE PATH "Path to installed hdf5")
set(glog_DIR ${LIBRARY_DIR}/Glog/lib/cmake/glog CACHE PATH "Path to installed glog")
set(Ceres_DIR ${LIBRARY_DIR}/Ceres/lib/cmake/Ceres CACHE PATH "Path to installed Ceres")

set(FREE_IMAGE_DIR /opt/homebrew/Cellar/freeimage/3.18.0)  
include_directories(${FREE_IMAGE_DIR}/include/)
link_directories(${FREE_IMAGE_DIR}/lib/)

# Use pre-compiled libraries on Windows
if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(FreeImage_INCLUDE_DIR ${LIBRARY_DIR}/FreeImage-3.18.0/Dist/x64/ CACHE PATH "Path to FreeImage header file")
        set(FreeImage_LIBRARY_DIR ${LIBRARY_DIR}/FreeImage-3.18.0/Dist/x64/ CACHE PATH "Path to FreeImage .lib/.dll folder")
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        set(FreeImage_INCLUDE_DIR ${LIBRARY_DIR}/FreeImage-3.18.0/Dist/x32/ CACHE PATH "Path to FreeImage header file")
        set(FreeImage_LIBRARY_DIR ${LIBRARY_DIR}/FreeImage-3.18.0/Dist/x32/ CACHE PATH "Path to FreeImage .lib/.dll folder")
    endif()
endif(WIN32)

#set c++ flags
set(CMAKE_CXX_STANDARD 14)
find_package(Eigen3 REQUIRED)
find_package(glog REQUIRED)
find_package(Ceres REQUIRED)
#find_package(OpenCV REQUIRED)
find_package(HDF5 REQUIRED COMPONENTS CXX)
#get_target_property(GLOG_DLL_PATH_DEBUG glog::glog IMPORTED_LOCATION_DEBUG)
#get_target_property(GLOG_DLL_PATH_RELEASE glog::glog IMPORTED_LOCATION_RELEASE)

# Define header and source files
set(HEADERS
    Eigen.h
    SimpleMesh.h
    Volume.h
    Rasterization.h
    FaceReconstruction.h
    FreeImageHelper.h
    FaceModel.h
    Optimizer.h
)

set(SOURCES
    FaceReconstruction.cpp
    Volume.cpp
    FreeImageHelper.cpp
)

link_directories(${FreeImage_LIBRARY_DIR})

add_executable(FaceReconstruction ${HEADERS} ${SOURCES})
target_link_libraries(FaceReconstruction
Ceres::ceres
Eigen3::Eigen)
target_link_libraries(FaceReconstruction Eigen3::Eigen ${OpenCV_LIBS} ${HDF5_CXX_LIBRARIES} freeimage)
target_include_directories(FaceReconstruction PUBLIC ${EIGEN3_INCLUDE_DIR} ${FreeImage_INCLUDE_DIR} ${HDF5_INCLUDE_DIRS})

# TODO: Add tests and install targets if needed.
# Visual Studio properties
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT FaceReconstruction)
set_property(TARGET FaceReconstruction PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/)
