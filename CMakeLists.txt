cmake_minimum_required(VERSION 3.5)

project(check_mesh_contains LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


##############################
### Find required packages ###
##############################

set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_MODULE_PATH}) # for finding the FindNumPy.cmake file


find_package(CGAL REQUIRED)
if(${CGAL_FOUND})
  include(${CGAL_USE_FILE})
else()
  message(STATUS "NOTICE: This demo requires CGAL and will not be compiled.")
endif()


set(CONDA_ENV "/opt/miniconda3/envs/py310")
set(PYTHON_INCLUDE_DIRS "${CONDA_ENV}/include/python3.10")
set(PYTHON_LIBRARIES "${CONDA_ENV}/lib/libpython3.so")
#set(BOOST_INCLUDE_DIRS "${CONDA_ENV}/include/")

find_package(PythonLibs)
find_package(PythonInterp)
find_package(NumPy REQUIRED)

find_package(Boost REQUIRED COMPONENTS system thread serialization) #system filesystem thread serialization
if (${Boost_MINOR_VERSION} LESS 67 )
    find_package(Boost 1.65.0 COMPONENTS python${PYTHON_VERSION_MAJOR} numpy${PYTHON_VERSION_MAJOR} REQUIRED) #system filesystem thread serialization
else()
    set(PYTHONVERSION ${PYTHON_VERSION_MAJOR}${PYTHON_VERSION_MINOR})
    find_package(Boost 1.67.0 COMPONENTS python${PYTHONVERSION} numpy${PYTHONVERSION} REQUIRED)
endif()

include_directories(${Boost_INCLUDE_DIRS})
link_directories(${Boost_LIBRARY_DIRS})

message("Boost includes ARE " ${Boost_INCLUDE_DIRS})
message("Boost LIBRARIES ARE " ${Boost_LIBRARY_DIRS})

message("PYTHON LIBRARIES ARE " ${PYTHON_LIBRARIES})
INCLUDE_DIRECTORIES(${PYTHON_INCLUDE_DIRS} ${PYTHON_NUMPY_INCLUDE_DIR} include)
LINK_DIRECTORIES(${PYTHON_LIBRARY_DIRS})


##############################
###  Build target library  ###
##############################
set(CMAKE_LD_FLAG "${CMAKE_LD_FLAGS} -shared -Wl -fPIC --export-dynamic -fopenmp -O3 -Wall")

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

add_library(MeshContains SHARED checker.cpp)
target_link_libraries(MeshContains ${Boost_LIBRARIES})
target_link_libraries(MeshContains ${PYTHON_LIBRARIES} ${CGAL_LIBRARIES})





