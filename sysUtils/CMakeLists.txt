cmake_minimum_required(VERSION 1.6.3)

PROJECT(sysutils)

set(RELEASE_TARGET "sysutils")
set(RELEASE_LIB "libsysutils.so")
set(DEBUG_TARGET "sysutils_debug")
set(DEBUG_LIB "libsysutils_debug.so")

set(CURL_RELEASE_TARGET "curlutils")
set(CURL_RELEASE_LIB "libcurlutils.so")
set(CURL_DEBUG_TARGET "curlutils_debug")
set(CURL_DEBUG_LIB "libcurlutils_debug.so")

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  set(SHADOW_ROOT_LIB_PATH "${STAGING_DIR_TARGET}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ELSE()
  set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ENDIF()

# ---------- Adding source files ---------------------------------------------------

FILE(GLOB_RECURSE SOURCES
        "src/sysUtils.c"
        "src/connectivity_finder.c"
     )

FILE(GLOB_RECURSE CURL_SOURCES
        "src/curlUtils.c"
     )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_LIBRARY(${RELEASE_TARGET} SHARED ${SOURCES})
ADD_LIBRARY(${CURL_RELEASE_TARGET} SHARED ${CURL_SOURCES})

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  ADD_LIBRARY(${DEBUG_TARGET} SHARED ${SOURCES})
  ADD_LIBRARY(${CURL_DEBUG_TARGET} SHARED ${CURL_SOURCES})
ENDIF()

# ---------- Adding compiler flags -----------------------------------------------------

INCLUDE_DIRECTORIES( "include"
                    ${INCLUDE_DIR_PATH}
                   )
target_compile_options(${RELEASE_TARGET} PRIVATE -c -g -fPIC -Wall)
target_compile_options(${CURL_RELEASE_TARGET} PRIVATE -c -g -fPIC -Wall)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  target_compile_options(${DEBUG_TARGET} PRIVATE -c -g -fPIC -Wall)
  target_compile_options(${CURL_DEBUG_TARGET} PRIVATE -c -g -fPIC -Wall)
ENDIF()

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")
set(LD5 "-L${LIB_PATH}/../../../src/share/libsccomm/bin")

set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4} ${LD5}")

TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                      curl
                      rt
                     )

TARGET_LINK_LIBRARIES(${CURL_RELEASE_TARGET}
                      curl
                      ssl
                      crypto
                      rt
                     )

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

  TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                        mxml
                        sccomm
                        pthread
                       )

  TARGET_LINK_LIBRARIES(${CURL_RELEASE_TARGET}
                        mxml
                        sccomm
                        pthread
                       )

  TARGET_LINK_LIBRARIES(${DEBUG_TARGET}
                        curl
                        mxml
                        sccomm
                        rt
                        pthread
                       )

  TARGET_LINK_LIBRARIES(${CURL_DEBUG_TARGET}
                        curl
                        ssl
                        crypto
                        mxml
                        sccomm
                        pthread
                        rt
                       )
ENDIF()

# ---------- Installing the targets ------------------------------------------------------------

INSTALL(TARGETS ${RELEASE_TARGET} LIBRARY DESTINATION lib)
INSTALL(TARGETS ${CURL_RELEASE_TARGET} LIBRARY DESTINATION lib)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  set_target_properties(${RELEASE_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)
  set_target_properties(${DEBUG_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)
  set_target_properties(${CURL_RELEASE_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)
  set_target_properties(${CURL_DEBUG_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)

  INSTALL(TARGETS ${DEBUG_TARGET} LIBRARY DESTINATION lib)
  INSTALL(TARGETS ${CURL_DEBUG_TARGET} LIBRARY DESTINATION lib)
ELSE()
  install(FILES "include/sysUtils.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
  install(FILES "include/curlUtils.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
ENDIF()

# ---------- Installing the symbols ------------------------------------------------------------

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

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

  add_custom_command(TARGET ${CURL_RELEASE_TARGET}
                     POST_BUILD
                     COMMAND ${STRIP} ${CURL_RELEASE_LIB}
                     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src
                    )

  add_custom_target(install_curl_symbols
      COMMAND ${PLATFORM_BREAKPAD_BINARY} ${CMAKE_CURRENT_SOURCE_DIR}/src/${CURL_DEBUG_LIB} > ${CMAKE_CURRENT_SOURCE_DIR}/src/${CURL_RELEASE_LIB}.sym
      COMMAND sed -i "1s/${CURL_DEBUG_LIB}/${CURL_RELEASE_LIB}/" ${CMAKE_CURRENT_SOURCE_DIR}/src/${CURL_RELEASE_LIB}.sym
      COMMAND mv -f ${CMAKE_CURRENT_SOURCE_DIR}/src/${CURL_RELEASE_LIB}.sym ${PLATFORM_SYMBOL_PATH}
      COMMAND ${CMAKE_COMMAND} -E echo "Debug symbol created for ${CURL_RELEASE_LIB}"
  )
  add_dependencies(install_curl_symbols ${CURL_RELEASE_TARGET} ${CURL_DEBUG_TARGET})

ENDIF()

