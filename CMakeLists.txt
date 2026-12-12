cmake_minimum_required(VERSION 3.16)
project(arrera_core VERSION 0.1.0 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

string(COMPARE EQUAL "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}" ARRERA_CORE_IS_TOP_LEVEL)
option(ARRERA_CORE_BUILD_TESTS "Build the arrera_core tests" ${ARRERA_CORE_IS_TOP_LEVEL})

qt_add_library(arrera_core STATIC
    include/arrera_core/version.h
    src/version.cpp
)
add_library(Arrera::Core ALIAS arrera_core)

set_target_properties(arrera_core PROPERTIES
    EXPORT_NAME Core
    POSITION_INDEPENDENT_CODE ON
)

target_compile_features(arrera_core PUBLIC cxx_std_17)

target_include_directories(arrera_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_definitions(arrera_core PRIVATE
    ARRERA_CORE_VERSION="${PROJECT_VERSION}"
)

target_link_libraries(arrera_core PUBLIC Qt::Core)

if(MSVC)
    target_compile_options(arrera_core PRIVATE /utf-8)
endif()

if(ARRERA_CORE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
