# Configuration file for user settings

if(DEFINED RENESAS_CCRH_TOOLCHAIN_PATH AND NOT RENESAS_CCRH_TOOLCHAIN_PATH STREQUAL "")
  message("Using RENESAS_CCRH_TOOLCHAIN_PATH given with cmake settings: ${RENESAS_CCRH_TOOLCHAIN_PATH}")
  file(TO_CMAKE_PATH ${RENESAS_CCRH_TOOLCHAIN_PATH} RENESAS_TOOLCHAIN_PATH)
elseif(DEFINED ENV{RENESAS_CCRH_TOOLCHAIN_PATH} AND NOT ENV{RENESAS_CCRH_TOOLCHAIN_PATH} STREQUAL "")
  message("Using RENESAS_CCRH_TOOLCHAIN_PATH defined in environment: $ENV{RENESAS_CCRH_TOOLCHAIN_PATH}")
  file(TO_CMAKE_PATH $ENV{RENESAS_CCRH_TOOLCHAIN_PATH} RENESAS_TOOLCHAIN_PATH)
else ()
  message(FATAL_ERROR "Toolchain path not defined. Please set RENESAS_CCRH_TOOLCHAIN_PATH variable to set the toolchain's bin folder")
endif()

if(NOT "${RENESAS_TOOLCHAIN_PATH}" STREQUAL "")
    set(ENV{RENESAS_TOOLCHAIN_PATH} "${RENESAS_TOOLCHAIN_PATH}")
endif()

function(find_compiler compiler_path compiler_exe)
    find_program(
        ${compiler_path} ${compiler_exe}
        PATHS $ENV{RENESAS_TOOLCHAIN_PATH} PATH_SUFFIXES bin
        NO_DEFAULT_PATH
    )
    if("${${compiler_path}}" STREQUAL "${compiler_path}-NOTFOUND")
        set(RENESAS_TOOLCHAIN_PATH "" CACHE PATH "Path to search for compiler.")
        message(FATAL_ERROR "Compiler not found, you can specify search path with\
            \"RENESAS_TOOLCHAIN_PATH\".")
    endif()
endfunction()