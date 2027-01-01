# Compilación de ReIV.asi equivalente a cmake/ReIV.vcxproj (Release, x86, MSVC). Ver docs/Build.md.
cmake_minimum_required(VERSION 3.25)

# Los ajustes globales se fijan en CMAKE_CXX_FLAGS: fuera los predeterminados de CMake
# (/O2, /DNDEBUG, /GR...), que cambiarían el código generado.
set(CMAKE_CONFIGURATION_TYPES Release CACHE STRING "" FORCE)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT ProgramDatabase)

project(ReIV LANGUAGES CXX)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "ReIV.asi exige MSVC x86 (configura con -A Win32).")
endif()
if(CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR)
    message(FATAL_ERROR "Compila fuera de las fuentes: -B build/cmake-out")
endif()

# /Zc:inline lo añade MSBuild; cl.exe no lo activa solo.
set(CMAKE_CXX_FLAGS "/W3 /EHsc /Zc:inline /FC")
set(CMAKE_CXX_FLAGS_RELEASE "/Od /Oi /Gy /GF /GS /fp:precise")
set(CMAKE_SHARED_LINKER_FLAGS "/machine:x86")
set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/DEBUG /INCREMENTAL:NO")
set(CMAKE_CXX_STANDARD_LIBRARIES "")

include(cmake/ReIVFromVcxproj.cmake)
reiv_read_vcxproj("${CMAKE_CURRENT_SOURCE_DIR}/cmake/ReIV.vcxproj")

add_library(ReIV SHARED ${REIV_SOURCES})
target_include_directories(ReIV PRIVATE ${REIV_INCLUDES})
target_link_libraries(ReIV PRIVATE ${REIV_LIBRARIES})
target_compile_options(ReIV PRIVATE /bigobj)
target_link_options(ReIV PRIVATE
    /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /DYNAMICBASE /NXCOMPAT /SAFESEH
    "/MANIFESTUAC:level='asInvoker' uiAccess='false'")
set_target_properties(ReIV PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    SUFFIX ".asi"
    DEFINE_SYMBOL ""
    # La expresión generadora evita la subcarpeta Release.
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin$<0:>"
    PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin$<0:>")
