cmake_minimum_required(VERSION 3.14)
project(TopDownShooter VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include headers
include_directories(${CMAKE_SOURCE_DIR}/inc)

# Source files
file(GLOB_RECURSE SOURCES
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})

# Find SFML
include(CheckIncludeFileCXX)

# Use SFML 2.5+ only
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
if (TARGET SFML::Graphics)
    message(STATUS "CMake: TARGET SFML::Graphics is available")
    target_link_libraries(${PROJECT_NAME} PRIVATE SFML::Graphics SFML::Window SFML::System)
else()
    message(STATUS "CMake: TARGET SFML::Graphics is NOT available")
    message(STATUS "CMake: SFML_LIBRARIES='${SFML_LIBRARIES}'")
    # fall back to variables provided by older Find modules
    target_link_libraries(${PROJECT_NAME} PRIVATE ${SFML_LIBRARIES})
endif()

message(STATUS "CMake: SFML_DIR='${SFML_DIR}'")

# Derive SFML root (used for include/lib/bin auto-detection later)
if (DEFINED SFML_DIR)
    get_filename_component(_p1 ${SFML_DIR} DIRECTORY)
    get_filename_component(_p2 ${_p1} DIRECTORY)
    get_filename_component(_p3 ${_p2} DIRECTORY)
    set(_sfml_root ${_p3})
endif()

# If the SFML CMake package didn't provide imported targets or SFML_LIBRARIES, try to construct them
if (NOT TARGET SFML::Graphics AND (NOT DEFINED SFML_LIBRARIES OR SFML_LIBRARIES STREQUAL ""))
    if (DEFINED SFML_DIR)
        # try to locate a lib folder next to the SFML package
        get_filename_component(_p1 ${SFML_DIR} DIRECTORY)
        get_filename_component(_p2 ${_p1} DIRECTORY)
        get_filename_component(_p3 ${_p2} DIRECTORY)
        set(_sfml_root ${_p3})
        set(_lib_dir "${_sfml_root}/lib")
        if (EXISTS ${_lib_dir})
            message(STATUS "Attempting to auto-detect SFML libs in ${_lib_dir}")

            # gather available files
            file(GLOB _all_libs RELATIVE ${_lib_dir} "${_lib_dir}/*")

            # detect whether this SFML distribution provides MinGW (.a) or MSVC (.lib) libs
            set(_has_a OFF)
            set(_has_lib OFF)
            foreach(_f IN LISTS _all_libs)
                if (_f MATCHES "\\.a$")
                    set(_has_a ON)
                elseif(_f MATCHES "\\.lib$")
                    set(_has_lib ON)
                endif()
            endforeach()

            if (MSVC AND _has_a AND NOT _has_lib)
                message(FATAL_ERROR "The SFML libraries found under ${_lib_dir} are MinGW-style (.a). Your current CMake generator/compiler is MSVC.\nPlease either: 1) use an MSVC-built SFML (with .lib import libraries), or 2) switch CMake to a MinGW generator that matches these .a libraries.\nExample: run cmake with -G \"MinGW Makefiles\" or point SFML_DIR to an MSVC build of SFML.")
            endif()

            set(_components graphics window system)
            set(_found_libs "")
            foreach(_c IN LISTS _components)
                set(_picked "")
                if (_has_lib)
                    # prefer MSVC-style import libs when available
                    set(_candidates "${_lib_dir}/sfml-${_c}.lib" "${_lib_dir}/sfml-${_c}-s.lib" "${_lib_dir}/libsfml-${_c}.lib")
                elseif (_has_a)
                    # MinGW-style static/import libs
                    set(_candidates "${_lib_dir}/libsfml-${_c}.a" "${_lib_dir}/libsfml-${_c}-s.a" "${_lib_dir}/libsfml-${_c}-d.a")
                else()
                    set(_candidates "")
                endif()

                foreach(_cand IN LISTS _candidates)
                    if (_cand AND EXISTS ${_cand})
                        set(_picked ${_cand})
                        break()
                    endif()
                endforeach()

                if (_picked)
                    list(APPEND _found_libs ${_picked})
                    message(STATUS "Found SFML lib for component ${_c}: ${_picked}")
                else()
                    message(WARNING "Could not find SFML lib for component ${_c} in ${_lib_dir}")
                endif()
            endforeach()

            if (_found_libs)
                # set SFML_LIBRARIES as a CMake list (not a single space-joined string)
                set(SFML_LIBRARIES ${_found_libs})
                message(STATUS "Auto-detected SFML_LIBRARIES='${SFML_LIBRARIES}'")
                target_include_directories(${PROJECT_NAME} PRIVATE ${_sfml_root}/include)
                # expand the list when linking
                target_link_libraries(${PROJECT_NAME} PRIVATE ${SFML_LIBRARIES})
            endif()
        endif()
    endif()
endif()

# Ensure include directories are available (some SFML packages expose variables)
if (DEFINED SFML_INCLUDE_DIRS)
    target_include_directories(${PROJECT_NAME} PRIVATE ${SFML_INCLUDE_DIRS})
elseif(DEFINED SFML_DIR)
    # Common SFML layout: <SFML root>/lib/cmake/SFML
    # Climb up from SFML_DIR to reach the SFML root, then add <root>/include
    get_filename_component(_p1 ${SFML_DIR} DIRECTORY)
    get_filename_component(_p2 ${_p1} DIRECTORY)
    get_filename_component(_p3 ${_p2} DIRECTORY)
    set(_sfml_root ${_p3})
    set(_include_path "${_sfml_root}/include")
    if (EXISTS ${_include_path})
        target_include_directories(${PROJECT_NAME} PRIVATE ${_include_path})
    else()
        message(WARNING "Could not auto-detect SFML include dir at ${_include_path}. If build fails, pass -DSFML_INCLUDE_DIRS=<path> to cmake.")
    endif()
endif()

if (WIN32 AND MSVC)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
endif()

# When building on Windows, copy SFML runtime DLLs from the SFML distribution's
# `bin` folder into the build output directory so the exe can run from the build
# folder without requiring changes to PATH.
if (WIN32)
    if (DEFINED _sfml_root)
        set(_sfml_bin "${_sfml_root}/bin")
        if (EXISTS ${_sfml_bin})
            # Ensure runtime output dir exists and copy the entire bin contents.
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/bin"
                COMMAND ${CMAKE_COMMAND} -E copy_directory "${_sfml_bin}" "${CMAKE_BINARY_DIR}/bin"
                COMMENT "Copying SFML runtime DLLs from ${_sfml_bin} to ${CMAKE_BINARY_DIR}/bin"
            )
        else()
            message(STATUS "SFML bin directory not found at ${_sfml_bin}; skipping DLL copy. If running the exe fails, copy SFML DLLs to ${CMAKE_BINARY_DIR}/bin or add the SFML bin to PATH.")
        endif()
    else()
        message(STATUS "SFML root not known (SFML_DIR not set); skipping automatic DLL copy. Pass -DSFML_DIR to cmake to enable DLL copying.")
    endif()
endif()
