cmake_minimum_required(VERSION 1.6.3)

PROJECT(httpclient)

set(RELEASE_TARGET "httpclient")
set(RELEASE_LIB "libhttpclient.so")
set(DEBUG_TARGET "httpclient_debug")
set(DEBUG_LIB "libhttpclient_debug.so")
set(APP_TARGET "http_client_test")

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  set(SHADOW_ROOT_LIB_PATH "${STAGING_DIR_TARGET}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ELSE()
  set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ENDIF()

# ---------- Adding source files ---------------------------------------------------

FILE(GLOB_RECURSE SOURCES
        "./HttpClient.cpp"
     )

FILE(GLOB_RECURSE APP_SOURCES
        "./HttpClientTest.cpp"
     )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_LIBRARY(${RELEASE_TARGET} SHARED ${SOURCES})

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  ADD_LIBRARY(${DEBUG_TARGET} SHARED ${SOURCES})
  ADD_EXECUTABLE(${APP_TARGET} ${SOURCES} ${APP_SOURCES})
ENDIF()

# ---------- Adding compiler flags -----------------------------------------------------

INCLUDE_DIRECTORIES( "."
                    ${INCLUDE_DIR_PATH}
                   )

target_compile_options(${RELEASE_TARGET} PRIVATE -c -g -lrt -O3 -fPIC -Wall)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  target_compile_options(${DEBUG_TARGET} PRIVATE -c -g -lrt -O3 -fPIC -Wall)
  target_compile_options(${APP_TARGET} PRIVATE -c -g -lrt -O3 -fPIC -Wall)
ENDIF()

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")

set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")

TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                      curl
                      z
                      ssl
                      crypto
                      rdkloggers
                      log4c
                     )

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

  TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                        rt
                        dl
                        jansson
                        mxml
                       )

  TARGET_LINK_LIBRARIES(${DEBUG_TARGET}
                        curl
                        z
                        ssl
                        crypto
                        rdkloggers
                        log4c
                        rt
                        dl
                        jansson
                        mxml
                       )

  TARGET_LINK_LIBRARIES(${APP_TARGET}
                        curl
                        z
                        ssl
                        crypto
                        rdkloggers
                        log4c
                        rt
                        dl
                        jansson
                        mxml
                        httpclient
                       )
ENDIF()

# ---------- Installing the targets ------------------------------------------------------------

INSTALL(TARGETS ${RELEASE_TARGET} LIBRARY DESTINATION lib)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  INSTALL(TARGETS ${DEBUG_TARGET} LIBRARY DESTINATION lib)
  INSTALL(TARGETS ${APP_TARGET} RUNTIME DESTINATION lib)
ELSE()
  install(FILES "HttpClient.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
ENDIF()

# ---------- Installing the symbols ------------------------------------------------------------

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

  add_custom_command(TARGET ${RELEASE_TARGET}
                     POST_BUILD
                     COMMAND ${STRIP} ${RELEASE_LIB}
                     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                    )

  add_custom_command(TARGET ${APP_TARGET}
                     POST_BUILD
                     COMMAND ${STRIP} ${APP_TARGET}
                     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                    )

  add_custom_target(install_symbols
      COMMAND ${PLATFORM_BREAKPAD_BINARY} ${CMAKE_CURRENT_SOURCE_DIR}/${DEBUG_LIB} > ${CMAKE_CURRENT_SOURCE_DIR}/${RELEASE_LIB}.sym
      COMMAND sed -i "1s/${DEBUG_LIB}/${RELEASE_LIB}/" ${CMAKE_CURRENT_SOURCE_DIR}/${RELEASE_LIB}.sym
      COMMAND mv -f ${CMAKE_CURRENT_SOURCE_DIR}/${RELEASE_LIB}.sym ${PLATFORM_SYMBOL_PATH}
      COMMAND ${CMAKE_COMMAND} -E echo "Debug symbol created for ${RELEASE_LIB}"
  )
  add_dependencies(install_symbols ${RELEASE_TARGET} ${DEBUG_TARGET})

ENDIF()

