cmake_minimum_required(VERSION 1.6.3)

PROJECT(xwenableLogging)

set(RELEASE_TARGET "xwenableLogging")
set(SHADOW_ROOT_LIB_PATH "${RDK_PROJECT_ROOT_PATH}/sdk/fsroot/src/vendor/img/fs/shadow_root/usr/lib")

# ---------- Adding source files ---------------------------------------------------

FILE(GLOB_RECURSE SOURCES 
        "app/rdkDynamicLoggingApp.cpp"
     )

# ---------- Adding library & executables to be built ----------------------------------------

ADD_EXECUTABLE(${RELEASE_TARGET} ${SOURCES})

# ---------- Adding compiler flags -----------------------------------------------------

INCLUDE_DIRECTORIES( "app"
                    ${INCLUDE_DIR_PATH}
                    ${INCLUDE_DIR_PATH}/rtmessage
                   )

target_compile_options(${RELEASE_TARGET} PRIVATE -c -O3 -fPIC -Wall)

# ---------- Adding linker flags ---------------------------------------------------------

set(LD1 "-L${LIB_PATH}")
set(LD2 "-Wl,-rpath-link=${LIB_PATH}")
set(LD3 "-L${SHADOW_ROOT_LIB_PATH}")
set(LD4 "-Wl,-rpath-link=${SHADOW_ROOT_LIB_PATH}")

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${LD1} ${LD2} ${LD3} ${LD4}")

TARGET_LINK_LIBRARIES(${RELEASE_TARGET}
                      rtMessage
                      rdkloggers
                     )

# ---------- Installing the targets ------------------------------------------------------------

set_target_properties(${RELEASE_TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/app)
INSTALL(TARGETS ${RELEASE_TARGET} RUNTIME DESTINATION bin)
