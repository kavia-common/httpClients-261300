/**
* If not stated otherwise in this file or this component's LICENSE
* file the following copyright and licenses apply:
*
* Copyright 2024 RDK Management
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
* http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
**/

#ifndef RDKC_CERT_UTILS
#define RDKC_CERT_UTILS

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

typedef enum  {
    DYNAMIC = 0,
    STATIC = 1,
}certType;

typedef enum  {
    P12 = 0,
    TEXT = 1,
}certFormat ;

typedef enum {
    XPKI_UTILS_SUCCESS = 0,
    INIT_XPKI_UTILS_FAILED,
    ERROR_IN_CERT_EXTRACTION,
    ERROR_IN_PASSPHRASE_EXTRACTION,
    ERROR_IN_CLEAR_CERTS,
    FAILED_TO_DELETE_CERT,
    FAILED_TO_DELETE_KEY,
    SYSTEM_COMMAND_FAILED,
    NO_CERTS_FOUND
} xpkiUtilErrorCode;

/*typedef enum {
    SECURE = 0,
    NONSECURE = 1,
}chipType;*/

typedef struct {
    certType certtype; // dynamic/xpki ?
    //chipType chiptype; // se51 ?
    certFormat certformat; // p12/ plain
}certConfig;

// Initialize xPKI utility with certificate format and secure chip type
xpkiUtilErrorCode initxPKIUtils(const certConfig* certConfig);

//Change cert config
xpkiUtilErrorCode reInitxPKIUtils(const certConfig* certConfig);

// Get xPKI certificate path based on certType
const char* getXPKICertPath() ;

// Get xPKI certificate password based on certType
const char* getXPKICertPass() ;

// Get xPKI key path based on certType
const char* getXPKIKeyPath() ;

// Get xPKI key based on certType
const char* getXPKICertPassKey();

//clear xpki cert and keys
xpkiUtilErrorCode clearXPKIData();

#endif