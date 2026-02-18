# Range between oldest version required for c++23
# and newest tested version
cmake_minimum_required(VERSION 3.20...4.0)

project(Example VERSION 1.0 
                DESCRIPTION "Simple C++23 CMake project template for small example tasks" 
                LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME} src/main.cpp)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE 
	/std:c++23preview 
	/permissive-)
    # Sets the Visual Studio startup project to our poject otherwise it will default to ALL_BUILD
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()