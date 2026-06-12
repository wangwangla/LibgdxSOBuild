cmake_minimum_required(VERSION 3.22.1)
project("buildso_native")

add_library(myapplication SHARED
        native-lib.cpp)

target_compile_features(myapplication PRIVATE cxx_std_17)

target_compile_options(myapplication PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter)

target_link_libraries(myapplication
        android
        log)

set(LIBGDX_JNI_DIR "${CMAKE_CURRENT_LIST_DIR}/libgdx")

if(EXISTS "${LIBGDX_JNI_DIR}/gdx2d/gdx2d.c")
    add_library(gdx SHARED
            "${LIBGDX_JNI_DIR}/com_badlogic_gdx_graphics_g2d_Gdx2DPixmap.cpp"
            "${LIBGDX_JNI_DIR}/com_badlogic_gdx_graphics_glutils_ETC1.cpp"
            "${LIBGDX_JNI_DIR}/com_badlogic_gdx_math_Matrix4.cpp"
            "${LIBGDX_JNI_DIR}/com_badlogic_gdx_utils_BufferUtils.cpp"
            "${LIBGDX_JNI_DIR}/gdx2d/gdx2d.c"
            "${LIBGDX_JNI_DIR}/etc1/etc1_utils.cpp"
            "${LIBGDX_JNI_DIR}/memcpy_wrap.c")

    target_include_directories(gdx PRIVATE
            "${LIBGDX_JNI_DIR}"
            "${LIBGDX_JNI_DIR}/gdx2d"
            "${LIBGDX_JNI_DIR}/etc1")

    target_compile_definitions(gdx PRIVATE __ANDROID__)
    target_compile_features(gdx PRIVATE cxx_std_17)
    target_compile_options(gdx PRIVATE
            -O2
            -Wall
            -Wextra
            -Wno-unused-parameter)

    target_link_libraries(gdx
            m
            log)

    message(STATUS "libgdx CMake target enabled: ${LIBGDX_JNI_DIR}")
else()
    message(WARNING "libgdx jni sources not found. Expected: ${LIBGDX_JNI_DIR}")
endif()