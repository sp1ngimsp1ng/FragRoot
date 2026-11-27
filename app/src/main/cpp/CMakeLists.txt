cmake_minimum_required(VERSION 3.22.1)
project("fragroot" C)

add_library(
    fragroot_native
    SHARED
    aes256.c
    exp.c
    fragroot_jni.c
)

target_include_directories(fragroot_native PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

find_library(log-lib log)

target_link_libraries(
    fragroot_native
    ${log-lib}
)
