cmake_minimum_required(VERSION 3.15)

project(cmor C)

# cmake . [-DCMOR_BUILD_SHARED=OFF|ON]
option(CMOR_BUILD_SHARED "Build shared library" ON)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(SRC_DIR "${PROJECT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL "" FORCE)

# collect all the library implementation files
file(GLOB SOURCES "${SRC_DIR}/*.c")

# If the shared library is built, PIC is needed for the objects
if(CMOR_BUILD_SHARED)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# build an object library that can be compiled once and linked twice
add_library(cmor_obj OBJECT ${SOURCES})
target_include_directories(cmor_obj PUBLIC ${INCLUDE_DIR})
# shows expanded files after preprocessing and save assembly files
target_compile_options(cmor_obj PRIVATE -save-temps)

# link object library into static library
add_library(cmor_static STATIC $<TARGET_OBJECTS:cmor_obj>)
target_include_directories(cmor_static PUBLIC ${INCLUDE_DIR})

# only link shared library, which requires PIC, when the option is ON
if(CMOR_BUILD_SHARED)
    add_library(cmor_shared SHARED $<TARGET_OBJECTS:cmor_obj>)
    target_include_directories(cmor_shared PUBLIC ${INCLUDE_DIR})
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(test_mcl tests/test_mcl.c)
    target_link_libraries(test_mcl PRIVATE cmor_static)
    if(NOT WIN32)
        target_link_libraries(test_mcl PRIVATE m)
    endif()
    add_test(NAME test_mcl COMMAND test_mcl)
endif()
