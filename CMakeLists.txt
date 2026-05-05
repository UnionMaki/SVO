cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(TestOpenCV)

set(OpenCV_DIR "C:/opencv_ready")

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

set(PROJECT_SOURCES
    code/ProcessedVideo.cpp
    code/FrameParametres.cpp
    code/TestingMetods.cpp
    code/ProcessingMethods.cpp
)

add_executable(my_app 
    code/main.cpp
    ${PROJECT_SOURCES}
)

target_link_libraries(my_app ${OpenCV_LIBS})

target_include_directories(my_app PRIVATE ${CMAKE_SOURCE_DIR}/code)

include(FetchContent)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(runTests
    test/test_main.cpp
    ${PROJECT_SOURCES}
)
target_link_libraries(runTests
    GTest::gtest_main
    ${OpenCV_LIBS}
)

target_include_directories(runTests PRIVATE ${googletest_SOURCE_DIR}/googletest/include)

target_include_directories(runTests PRIVATE ${CMAKE_SOURCE_DIR})
target_include_directories(runTests PRIVATE ${CMAKE_SOURCE_DIR}/code)
target_include_directories(runTests PRIVATE ${CMAKE_SOURCE_DIR}/test)


include(GoogleTest)
gtest_discover_tests(runTests)