cmake_minimum_required(VERSION 1.6.3)

PROJECT(streamutils)

set(RELEASE_TARGET "streamutils")
set(RELEASE_LIB "libstreamutils.so")
set(DEBUG_TARGET "streamutils_debug")
set(DEBUG_LIB "libstreamutils_debug.so")

set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")

# ---------- Adding source files ---------------------------------------------------

FILE(GLOB_RECURSE SOURCES 
        "src/streamUtils.c"
     )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_LIBRARY(${RELEASE_TARGET} SHARED ${SOURCES})
ADD_LIBRARY(${DEBUG_TARGET} SHARED ${SOURCES})

# ---------- Adding compiler flags -----------------------------------------------------

INCLUDE_DIRECTORIES("include"
                    "../sysUtils/include"
                    ${INCLUDE_DIR_PATH}
                    ${INCLUDE_DIR_PATH}/../../../src/share/libsccomm/inc
                    ${INCLUDE_DIR_PATH}/../../../src/share/sc_config
                    ${RDK_PROJECT_ROOT_PATH}/sysapps/apps/cgi/librdkcstream
                    ${RDK_PROJECT_ROOT_PATH}/sysapps/apps/cgi/libcgicomm/inc
                    ${RDK_PROJECT_ROOT_PATH}/sysapps/apps/hydra/include
                   )

target_compile_options(${RELEASE_TARGET} PRIVATE -c -g -fPIC -Wall)
target_compile_options(${DEBUG_TARGET} PRIVATE -c -g -fPIC -Wall)

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")
set(LD5 "-L${LIB_PATH}/../../../src/share/libsccomm/bin")

set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4} ${LD5}")

TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                      sysutils
                      rt
                     )

TARGET_LINK_LIBRARIES(${DEBUG_TARGET}
                      sysutils
                      rt
                     )

# ---------- Installing the targets ------------------------------------------------------------

set_target_properties(${RELEASE_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)
set_target_properties(${DEBUG_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)

INSTALL(TARGETS ${RELEASE_TARGET} LIBRARY DESTINATION lib)
INSTALL(TARGETS ${DEBUG_TARGET} LIBRARY DESTINATION lib)

# ---------- Installing the symbols ------------------------------------------------------------

add_custom_command(TARGET ${RELEASE_TARGET}
                   POST_BUILD
                   COMMAND ${STRIP} ${RELEASE_LIB}
                   WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
                  )

add_custom_target(install_symbols
    COMMAND ${PLATFORM_BREAKPAD_BINARY} ${CMAKE_CURRENT_SOURCE_DIR}/src/${DEBUG_LIB} > ${CMAKE_CURRENT_SOURCE_DIR}/src/${RELEASE_LIB}.sym
    COMMAND sed -i "1s/${DEBUG_LIB}/${RELEASE_LIB}/" ${CMAKE_CURRENT_SOURCE_DIR}/src/${RELEASE_LIB}.sym
    COMMAND mv -f ${CMAKE_CURRENT_SOURCE_DIR}/src/${RELEASE_LIB}.sym ${PLATFORM_SYMBOL_PATH}
    COMMAND ${CMAKE_COMMAND} -E echo "Debug symbol created for ${RELEASE_LIB}"
)
add_dependencies(install_symbols ${RELEASE_TARGET} ${DEBUG_TARGET})

