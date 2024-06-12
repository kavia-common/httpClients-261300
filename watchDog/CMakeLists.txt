cmake_minimum_required(VERSION 1.6.3)

PROJECT(watchDogTimer)

set(RELEASE_TARGET "watchDogTimer")
set(DEBUG_TARGET "watchDogTimer_debug")

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  set(SHADOW_ROOT_LIB_PATH "${STAGING_DIR_TARGET}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ELSE()
  set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ENDIF()

# ---------- Adding required definition flags ---------------------------------

ADD_DEFINITIONS(-DBREAKPAD)

# ---------- Adding source files ------------------------------------------------

FILE(GLOB_RECURSE SOURCES
        "watchDogTimer.cpp"
        "Main.cpp"
     )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_EXECUTABLE(${RELEASE_TARGET} ${SOURCES})

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  ADD_EXECUTABLE(${DEBUG_TARGET} ${SOURCES})
ENDIF()

# ---------- Adding compiler flags -----------------------------------------------

INCLUDE_DIRECTORIES( "."
                    ${INCLUDE_DIR_PATH}
                    ${INCLUDE_DIR_PATH}/rtmessage
                   )

target_compile_options(${RELEASE_TARGET} PRIVATE -c -g -O3 -fPIC -Wall -fpermissive)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  target_compile_options(${DEBUG_TARGET} PRIVATE -c -g -O3 -fPIC -Wall -fpermissive)
ENDIF()

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")

TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                      rdkloggers
                      pthread
                      log4c
                      breakpadwrap
                      breakpad_client
                     )

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

  TARGET_LINK_LIBRARIES(${DEBUG_TARGET}
                        rdkloggers
                        pthread
                        log4c
                        breakpadwrap
                        breakpad_client
                       )
ENDIF()

# ---------- Installing the targets --------------------------------------------------

INSTALL(TARGETS ${RELEASE_TARGET} RUNTIME DESTINATION bin)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  INSTALL(TARGETS ${DEBUG_TARGET} RUNTIME DESTINATION bin)
ENDIF()

# ---------- Installing the symbols ------------------------------------------------------------

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

  add_custom_command(TARGET ${RELEASE_TARGET}
                     POST_BUILD
                     COMMAND ${STRIP} ${RELEASE_TARGET}
                     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                    )

  add_custom_target(install_symbols
      COMMAND ${PLATFORM_BREAKPAD_BINARY} ${CMAKE_CURRENT_SOURCE_DIR}/${DEBUG_TARGET} > ${CMAKE_CURRENT_SOURCE_DIR}/${RELEASE_TARGET}.sym
      COMMAND sed -i "1s/${DEBUG_TARGET}/${RELEASE_TARGET}/" ${CMAKE_CURRENT_SOURCE_DIR}/${RELEASE_TARGET}.sym
      COMMAND mv -f ${CMAKE_CURRENT_SOURCE_DIR}/${RELEASE_TARGET}.sym ${PLATFORM_SYMBOL_PATH}
      COMMAND ${CMAKE_COMMAND} -E echo "Debug symbol created for ${RELEASE_TARGET}"
  )
  add_dependencies(install_symbols ${RELEASE_TARGET} ${DEBUG_TARGET})

ENDIF()

