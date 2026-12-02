cmake_minimum_required(VERSION 3.22.1)
project(NexusEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_ANDROID_NDK)
    set(CMAKE_ANDROID_NDK ${ANDROID_NDK})
endif()

# --- Glue de NativeActivity (viene dentro del NDK) ---
set(NATIVE_APP_GLUE_DIR ${CMAKE_ANDROID_NDK}/sources/android/native_app_glue)
add_library(native_app_glue STATIC ${NATIVE_APP_GLUE_DIR}/android_native_app_glue.c)
target_include_directories(native_app_glue PUBLIC ${NATIVE_APP_GLUE_DIR})

# --- Motor NEXUS (libreria estatica) ---
file(GLOB_RECURSE NEXUS_ENGINE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/engine/*.cpp)

add_library(nexus_engine STATIC ${NEXUS_ENGINE_SOURCES})
target_include_directories(nexus_engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/engine)
target_compile_options(nexus_engine PRIVATE -Wall -Wextra)
target_link_libraries(nexus_engine PUBLIC native_app_glue android log EGL GLESv3)

# --- Libreria que carga NativeActivity (libnexus.so) ---
add_library(nexus SHARED ${CMAKE_CURRENT_SOURCE_DIR}/app/src/main/cpp/main.cpp)
set_target_properties(nexus PROPERTIES LINK_FLAGS "-u ANativeActivity_onCreate")
target_link_libraries(nexus PRIVATE nexus_engine)

# Alineacion de segmentos ELF a 16 KB: requerida por telefonos con paginas de 16 KB.
# Tambien funciona en telefonos de 4 KB.
target_link_options(nexus PRIVATE -Wl,-z,max-page-size=16384)
