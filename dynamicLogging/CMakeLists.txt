cmake_minimum_required(VERSION 1.6.3)

PROJECT(dynamiclogging)

set(LIB_RELEASE_TARGET "rdkdynamiclog")
set(APP_TARGET "enableLogging")
set(TEST_APP_TARGET "enable_dynamic_log")

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  set(SHADOW_ROOT_LIB_PATH "${STAGING_DIR_TARGET}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
  set(MXML_PATH "${STAGING_DIR_TARGET}/sdk/fsroot/src/amba/prebuild/third-party/armv8-a/mxml/usr/lib")
ELSE()
  set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")
ENDIF()

# ---------- Adding source files ---------------------------------------------------

FILE(GLOB_RECURSE LIB_SOURCES 
        "util/*.cpp"
     )

FILE(GLOB_RECURSE APP_SOURCES 
        "app/rdkDynamicLoggingApp.cpp"
     )

FILE(GLOB_RECURSE TEST_APP_SOURCES 
        "test/sample.cpp"
     )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_LIBRARY(${LIB_RELEASE_TARGET} SHARED ${LIB_SOURCES})
ADD_EXECUTABLE(${APP_TARGET} ${APP_SOURCES})

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  ADD_EXECUTABLE(${TEST_APP_TARGET} ${TEST_APP_SOURCES})
ENDIF()

# ---------- Adding compiler flags -----------------------------------------------------

INCLUDE_DIRECTORIES( "util"
                     "app"
                    ${INCLUDE_DIR_PATH}
                    ${INCLUDE_DIR_PATH}/rtmessage
                   )

target_compile_options(${LIB_RELEASE_TARGET} PRIVATE -c -fPIC -Wall)
target_compile_options(${APP_TARGET} PRIVATE -c -O3 -fPIC -Wall)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  target_compile_options(${TEST_APP_TARGET} PRIVATE -c -O3 -fPIC -Wall)
ENDIF()

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")
#Yocto Specific
set(LD5 "-L${MXML_PATH}")

set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")

TARGET_LINK_LIBRARIES(${LIB_RELEASE_TARGET}
                      rtMessage
                     )

TARGET_LINK_LIBRARIES(${APP_TARGET}
                      rtMessage
                      rdkloggers
                      mxml
                     )

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))

  TARGET_LINK_LIBRARIES(${TEST_APP_TARGET}
                        rtMessage
                        rdkloggers
                        rdkdynamiclog
                       )
ENDIF()

# ---------- Installing the targets ------------------------------------------------------------

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  set_target_properties(${LIB_RELEASE_TARGET} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/util)
  set_target_properties(${APP_TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/app)
ENDIF()

INSTALL(TARGETS ${LIB_RELEASE_TARGET} LIBRARY DESTINATION lib)
INSTALL(TARGETS ${APP_TARGET} RUNTIME DESTINATION bin)

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  set_target_properties(${TEST_APP_TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/test)
  INSTALL(TARGETS ${TEST_APP_TARGET} RUNTIME DESTINATION bin)
ENDIF()

IF("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3")
  INSTALL(FILES "util/rdk_dynamic_logging_util.h" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
ENDIF()
