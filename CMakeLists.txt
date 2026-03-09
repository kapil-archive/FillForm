cmake_minimum_required(VERSION 3.22)

project(whisper_jni)

add_library(
        whisper-jni
        SHARED
        whisper_jni.cpp
)

add_subdirectory(whisper.cpp)

target_link_libraries(
        whisper-jni
        whisper
        android
        log
)