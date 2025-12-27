# cmake_minimum_required(VERSION 3.10)
# project(CityPlanner)

# set(CMAKE_CXX_STANDARD 17)

# set(SFML_DIR "C:/SFML/lib/cmake/SFML")
# find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)


# file(GLOB SRC_FILES src/*.cpp)

# add_executable(CityPlanner ${SRC_FILES})

# target_include_directories(CityPlanner PRIVATE include)

# target_link_libraries(CityPlanner sfml-graphics sfml-window sfml-system sfml-audio)

# # Copy resources directory to build output so runtime can find fonts/images
# file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_BINARY_DIR})

cmake_minimum_required(VERSION 3.10)
project(CityPlanner)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SRC_FILES src/*.cpp)

add_executable(CityPlanner ${SRC_FILES})

target_include_directories(CityPlanner PRIVATE include)

set(SFML_DIR "C:/SFML/lib/cmake/SFML")

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

target_link_libraries(CityPlanner PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)
