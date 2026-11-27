cmake_minimum_required(VERSION 3.22.1)
project("fragroot" C)

file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/ko")

set(FRAGROOT_INCBIN_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/splicehelper"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android12-5.10.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android13-5.10.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android13-5.15.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android14-5.15.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android14-6.1.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android15-6.6.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android16-6.12.ko"
    "${CMAKE_CURRENT_SOURCE_DIR}/ko/fragroot-android17-6.18.ko"
)

foreach(incbin_path IN LISTS FRAGROOT_INCBIN_FILES)
    if(NOT EXISTS "${incbin_path}")
        file(TOUCH "${incbin_path}")
    endif()
endforeach()

add_library(
    fragroot_native
    SHARED
    aes256.c
    exp.c
    fragroot_jni.c
    hook_stubs.c
)

target_include_directories(fragroot_native PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

find_library(log-lib log)

target_link_libraries(
    fragroot_native
    ${log-lib}
)
