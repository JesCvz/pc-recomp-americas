cmake_minimum_required(VERSION 3.20)

project(pc_recomp_scaffold VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

function(recomp_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(recomp_runtime STATIC
    src/null_renderer.cpp
    src/runtime.cpp
)

target_include_directories(recomp_runtime
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(recomp_runtime PUBLIC cxx_std_20)
recomp_enable_warnings(recomp_runtime)

add_executable(recomp_app
    src/main.cpp
)

target_link_libraries(recomp_app PRIVATE recomp_runtime)
recomp_enable_warnings(recomp_app)

include(CTest)

if(BUILD_TESTING)
    add_executable(recomp_smoke_tests
        tests/smoke_tests.cpp
    )

    target_link_libraries(recomp_smoke_tests PRIVATE recomp_runtime)
    recomp_enable_warnings(recomp_smoke_tests)

    add_test(NAME recomp_smoke_tests COMMAND recomp_smoke_tests)
endif()
