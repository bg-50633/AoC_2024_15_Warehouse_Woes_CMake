# CMakeList.txt : CMake project for AoC_2024_15_Warehouse_Woes_CMake, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project ("AoC_2024_15_Warehouse_Woes_CMake")

# GoogleTest requires at least C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Include directories
include_directories (01_Header)

# Add source to this project's executable.
add_executable (AoC_2024_15_Warehouse_Woes_CMake 02_Source/AoC_2024_15_Warehouse_Woes.cpp 
												 02_Source/Robot.cpp 
												 02_Source/Warehouse.cpp)

# Copy resource files to build directory
configure_file(03_Resources/Map.txt Map.txt COPYONLY)
configure_file(03_Resources/RobotMovements.txt RobotMovements.txt COPYONLY)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET AoC_2024_15_Warehouse_Woes_CMake PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
enable_testing()

add_executable(${PROJECT_NAME}_test 04_Test/DemoTest.cpp
									02_Source/Robot.cpp 
									02_Source/Warehouse.cpp)

target_include_directories(${PROJECT_NAME}_test PRIVATE 01_Header)

# Link with GoogleTest
target_link_libraries(${PROJECT_NAME}_test GTest::gtest_main)

# Add test
add_test(NAME ${PROJECT_NAME}_Tests COMMAND ${PROJECT_NAME}_test)
