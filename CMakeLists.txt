##########################################################################
# If not stated otherwise in this file or this component's LICENSE
# file the following copyright and licenses apply:
#
# Copyright 2019 RDK Management
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
##########################################################################
cmake_minimum_required(VERSION 1.6.3)

PROJECT(utility)

SET(LIB_TYPE SHARED)

IF(NOT DEFINED PROJECT_ROOT)
        GET_FILENAME_COMPONENT(PROJECT_ROOT "." ABSOLUTE)
ENDIF(NOT DEFINED PROJECT_ROOT)

GET_FILENAME_COMPONENT(SYSUTILS_ROOT "${PROJECT_ROOT}/sysUtils" ABSOLUTE)
GET_FILENAME_COMPONENT(HTTPCLIENT_ROOT "${PROJECT_ROOT}/httpclient" ABSOLUTE)
GET_FILENAME_COMPONENT(RFCCONFIG_ROOT "${PROJECT_ROOT}/RFCConfig" ABSOLUTE)
GET_FILENAME_COMPONENT(DYNAMICLOGGING_ROOT "${PROJECT_ROOT}/dynamicLogging" ABSOLUTE)
GET_FILENAME_COMPONENT(MISC_ROOT "${PROJECT_ROOT}/misc" ABSOLUTE)
GET_FILENAME_COMPONENT(WATCHDOG_ROOT "${PROJECT_ROOT}/watchDog" ABSOLUTE)

ADD_SUBDIRECTORY(${SYSUTILS_ROOT})
ADD_SUBDIRECTORY(${HTTPCLIENT_ROOT})
ADD_SUBDIRECTORY(${RFCCONFIG_ROOT})
ADD_SUBDIRECTORY(${DYNAMICLOGGING_ROOT})
ADD_SUBDIRECTORY(${MISC_ROOT})
ADD_SUBDIRECTORY(${WATCHDOG_ROOT})

IF(NOT("$ENV{XCAM_MODEL}" STREQUAL "XHB1" OR "$ENV{XCAM_MODEL}" STREQUAL "XHC3"))
  GET_FILENAME_COMPONENT(SSHUTILITY "${PROJECT_ROOT}/sshUtility" ABSOLUTE)
  GET_FILENAME_COMPONENT(XWDYNAMICLOGGING "${PROJECT_ROOT}/xwdynamicLogging" ABSOLUTE)
  GET_FILENAME_COMPONENT(STREAMUTILS "${PROJECT_ROOT}/streamUtils" ABSOLUTE)

  ADD_SUBDIRECTORY(${SSHUTILITY})
  ADD_SUBDIRECTORY(${XWDYNAMICLOGGING})
  ADD_SUBDIRECTORY(${STREAMUTILS})
ENDIF()

