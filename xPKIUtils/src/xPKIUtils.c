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

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/stat.h>

#include "rdk_debug.h"
#include "secure_wrapper.h"
#include "sysUtils.h"
#include "xPKIUtils.h"

#define TEMP_XPKI_CERT_PATH "/tmp/temp_xpki_cert"
#define STATIC_CERT_WITH_NO_SSA_PATH "/tmp/.cfgStaticxpki"

#define MAX_LEN 256
#define StaticCertPath "/etc/ssl/certs/staticXpkiCrt.pk12"
#ifndef XCAM2
    #define DynamicCertPath "/opt/usr_config/xpki.p12"
#else
    #define DynamicCertPath  "/opt/usr_config/devicecert_1.pk12"
#endif

#define xPKICert "/opt/usr_config/xpkicert.pem"
#define xPKIKey "/opt/usr_config/xpkikey.pem"

#define KeyGenBinaryPath "/usr/bin/rdkssacli"
#define GetConfigFilePath "/usr/bin/GetConfigFile"
#define dynamic_ssa_passwd_parameter "{STOR=GET,SRC=kquhqtoczcbx,DST=/dev/stdout}"
#define static_ssa_passwd_parameter "{STOR=GET,SRC=mamjwwgtfwpa,DST=/dev/stdout}"
#define SecureChipPassword "changeit"
#define EncryptedCertPath  "/etc/parodus/mamjwwgtf.wpa"
#define DecCmd "configparamgen jx"

xpkiUtilErrorCode isXPKIUtilInitialized = INIT_XPKI_UTILS_FAILED;
static bool isXPKIExtracted = false;
static certType _certtype = DYNAMIC;
static certFormat _certformat = P12;
//static chipType _chiptype = NONSECURE;
static char certPassphrase[MAX_LEN] ;  // To hold up to 255 characters + null terminator

//Returns true if file exist
static bool checkFile(const char* file) {
    struct stat fileStat;

    if (stat(file, &fileStat) == 0) {
        if (fileStat.st_size > 0) {
            return true;
        } else {
            if (remove(file) == 0) {
                return false;
            } else {
                printf("%s(%d) Failed to delete file %s \n",  __FILE__, __LINE__, file);
                return false;
            }
        }
    } else {
        return false;
    }
}

//Api to get xpki password
static int extractxPKIPassphrase() {
    char buf[MAX_LEN];
    char cmd[MAX_LEN];
    memset(buf, 0, sizeof(buf));
    memset(cmd, 0, sizeof(cmd));
    memset(certPassphrase,0, sizeof(certPassphrase));
#ifdef YOCTO_BUILD
    errno rc = -1;
#endif

    if ( (_certtype == DYNAMIC) && ( true == checkFile(DynamicCertPath) ) )  {
        printf("%s(%d): Using xPKI Dynamic Certs connection certname: %s\n", __FILE__, __LINE__,DynamicCertPath);
        if (access(KeyGenBinaryPath, F_OK) != -1) {
            FILE *fp = NULL;
            fp = v_secure_popen("r", "%s \"%s\"", KeyGenBinaryPath, dynamic_ssa_passwd_parameter);
            if (NULL == fp) {
                printf("%s(%d): Error in getting passphrase for Dynamic certificate-popen error\n",__FILE__, __LINE__);
                return ERROR_IN_PASSPHRASE_EXTRACTION;
            }
            if (NULL == fgets(buf, sizeof(buf) - 1, fp)) {
                printf("%s(%d): Error in getting passphrase for Dynamic certificate-fgets error\n",__FILE__, __LINE__);
                v_secure_pclose(fp);
                return ERROR_IN_PASSPHRASE_EXTRACTION;
            }
            v_secure_pclose(fp);
            buf[strcspn(buf, "\n")] = '\0';
        } else {
#ifdef YOCTO_BUILD
        strcpy_s(buf, MAX_LEN, SecureChipPassword);
#else
        strncpy(buf, SecureChipPassword,MAX_LEN-1);
        buf[MAX_LEN-1] = '\0';
#endif
        }
    } else if ((_certtype == STATIC) && ( true == checkFile(StaticCertPath) ) ) {
        FILE *fp = NULL;
        /* Static device certificate present */
        printf("%s(%d): Using xPKI Static Certs connection certname: %s\n",__FILE__, __LINE__,StaticCertPath);
        if (access(KeyGenBinaryPath, F_OK) != -1) {
            fp = v_secure_popen("r", "%s \"%s\"", KeyGenBinaryPath, static_ssa_passwd_parameter);
        } else if (access(GetConfigFilePath, F_OK) != -1) {
            /* Static device certificate with no SSA support present */
            v_secure_system("%s %s", GetConfigFilePath, STATIC_CERT_WITH_NO_SSA_PATH);
            fp = fopen(STATIC_CERT_WITH_NO_SSA_PATH, "r");
        } else {
            char cmd[MAX_LEN] = {'\0'};
            int ret = 0;
            sprintf(cmd, "%s %s %s >/dev/null 2>&1",DecCmd,EncryptedCertPath,STATIC_CERT_WITH_NO_SSA_PATH);
            ret = exec_sys_command(cmd, NULL);
            if (ret != 0) {
                printf("%s(%d): execute system command %s failed\n",__FILE__, __LINE__,cmd);
                return SYSTEM_COMMAND_FAILED;
            }
            fp = fopen(STATIC_CERT_WITH_NO_SSA_PATH, "r");
        }
        if (NULL == fp) {
            printf("%s(%d): Error in getting passphrase for static certificate-open failed\n",__FILE__, __LINE__);
            return ERROR_IN_PASSPHRASE_EXTRACTION;
        }

        if (NULL == fgets(buf, sizeof(buf) - 1, fp)) {
            printf("%s(%d): Error in getting passphrase for static certificate-fgets failed\n",__FILE__, __LINE__);
            v_secure_pclose(fp);
            return ERROR_IN_PASSPHRASE_EXTRACTION;
        }
        v_secure_pclose(fp);
        buf[strcspn(buf, "\n")] = '\0';
    } else {
        printf("%s(%d): No valid device certificates found\n",__FILE__, __LINE__);
        return NO_CERTS_FOUND;
    }
#ifdef YOCTO_BUILD
    rc |= strcpy_s(certPassphrase, MAX_LEN, buf);
    if (rc != EOK)
    {
        ERR_CHK(rc);
        return EPERM;
    }
#else
    strncpy(certPassphrase,buf,MAX_LEN-1);
    certPassphrase[MAX_LEN-1] = '\0';
#endif
    return XPKI_UTILS_SUCCESS;
}

//Api to extact p12 cert
static int extractXPKI ()
{
    int ret = 0;
    char cmd[MAX_LEN];
    char p12cert[MAX_LEN];
    memset(cmd, 0, sizeof(cmd));
    memset(p12cert, 0, sizeof(p12cert));

    char *temp_path = TEMP_XPKI_CERT_PATH;

    if( 0 == strlen(certPassphrase) ) {
        ret = extractxPKIPassphrase();
        if(0 != ret) {
            printf("%s(%d): Error in extracting passphrase\n",__FILE__, __LINE__);
            return ERROR_IN_PASSPHRASE_EXTRACTION;
        }
    }

    if ( (_certtype == DYNAMIC) && ( true == checkFile(DynamicCertPath) ) )  {
        strncpy(p12cert,DynamicCertPath,MAX_LEN-1);
        p12cert[MAX_LEN-1] = '\0';
    } else if ((_certtype == STATIC) && ( true == checkFile(StaticCertPath) ) ) {
        strncpy(p12cert,StaticCertPath,MAX_LEN-1);
        p12cert[MAX_LEN-1] = '\0';
    }

    /* Parse the pks12 certificate to get the client certiciate and client key */
#ifdef YOCTO_BUILD
    errno rc = -1;
    rc = sprintf_s(cmd, sizeof(cmd), "openssl pkcs12 -nodes -password pass:%s -in %s -out %s", certPassphrase, p12cert, temp_path);
    if (rc < EOK) {
        ERR_CHK(rc);
    }
#else
    sprintf(cmd, "openssl pkcs12 -nodes -password pass:%s -in %s -out %s", certPassphrase, p12cert, temp_path);
#endif
    ret = exec_sys_command(cmd, NULL);
    if (ret != 0) {
        printf("%s(%d):execute system command %s failed\n", __FILE__, __LINE__,cmd);
        return SYSTEM_COMMAND_FAILED;
    }

    /* Get the client certificate */
    memset(cmd, '\0', sizeof(cmd));
#ifdef YOCTO_BUILD
    rc = sprintf_s(cmd, sizeof(cmd), "sed -n '/--BEGIN CERTIFICATE--/,/--END CERTIFICATE--/p' %s > %s", temp_path, xPKICert);
    if (rc < EOK) {
        ERR_CHK(rc);
    }
#else
    sprintf(cmd, "sed -n '/--BEGIN CERTIFICATE--/,/--END CERTIFICATE--/p' %s > %s", temp_path, xPKICert);
#endif
    printf("%s(%d) Command is %s\n", __FILE__, __LINE__,cmd);
    ret = exec_sys_command(cmd, NULL);
    if (ret != 0) {
        printf("%s(%d):execute system command %s failed\n", __FILE__, __LINE__,cmd);
        return SYSTEM_COMMAND_FAILED;
    }

    /* Get the client certificate key */
    memset(cmd, '\0', sizeof(cmd));
#ifdef YOCTO_BUILD
    rc = sprintf_s(cmd, sizeof(cmd), "sed -n '/--BEGIN PRIVATE KEY--/,/--END PRIVATE KEY--/p' %s > %s", temp_path, xPKIKey);
    if (rc < EOK) {
        ERR_CHK(rc);
    }
#else
    sprintf(cmd, "sed -n '/--BEGIN PRIVATE KEY--/,/--END PRIVATE KEY--/p' %s > %s", temp_path, xPKIKey);
#endif
    printf("%s(%d):Command is %s\n",__FILE__, __LINE__,cmd);
    ret = exec_sys_command(cmd, NULL);
    if (ret != 0) {
        printf("%s(%d):execute system command %s failed\n", __FILE__, __LINE__,cmd);
        return SYSTEM_COMMAND_FAILED;
    }

    memset(cmd, '\0', sizeof(cmd));
#ifdef YOCTO_BUILD
    rc = sprintf_s(cmd, sizeof(cmd), "rm -rf %s", temp_path);
    if (rc < EOK) {
        ERR_CHK(rc);
    }
#else
    sprintf(cmd, "rm -rf %s", temp_path);
#endif
    printf("%s(%d):Command is %s\n",__FILE__, __LINE__,cmd);
    ret = exec_sys_command(cmd, NULL);
    if (ret != 0) {
        printf("%s(%d):execute system command %s failed\n",__FILE__, __LINE__,cmd);
        return SYSTEM_COMMAND_FAILED;
    }
    printf("%s(%d):%s--\n",__FILE__, __LINE__,__FUNCTION__);
    return XPKI_UTILS_SUCCESS;
}

// Initialize xPKI utility with certificate format and secure chip type
xpkiUtilErrorCode initxPKIUtils(const certConfig* certConfig) {
    if ( isXPKIUtilInitialized == XPKI_UTILS_SUCCESS ) {
        printf("%s(%d)%s:xPKIUtils is already initialized \n",__FILE__, __LINE__,__FUNCTION__);
        return XPKI_UTILS_SUCCESS;
    }

    xpkiUtilErrorCode ret = 0 ;
    _certtype = certConfig->certtype;
    _certformat = certConfig->certformat;

    //ensure xpki cert is extracted in case of text format
    if (false == isXPKIExtracted ) {
        if ( _certformat == TEXT )  {
            if( false == checkFile(xPKICert)) {
                ret =  extractXPKI();
                if( 0 != ret ) {
                    return ret;
                }
            }
        }
        if ( _certformat == P12 ) {
            ret = extractxPKIPassphrase();
            if(0 !=  ret) {
                return ret;
            }
        }
        isXPKIExtracted = true;
    }
    isXPKIUtilInitialized = XPKI_UTILS_SUCCESS;
    //_chiptype = certConfig->chiptype;
    return isXPKIUtilInitialized;
}

//Change cert config
xpkiUtilErrorCode reInitxPKIUtils(const certConfig* certConfig) {
    xpkiUtilErrorCode ret = 0;
    ret = clearXPKIData();
    if( INIT_XPKI_UTILS_FAILED != ret ) {
        printf("%s(%d)%s:Error in clearing existing certs \n",__FILE__, __LINE__,__FUNCTION__);
        return ret;
    }
    ret = initxPKIUtils(certConfig);
    if ( ret == XPKI_UTILS_SUCCESS ) {
        return XPKI_UTILS_SUCCESS;
    }
    else {
        return INIT_XPKI_UTILS_FAILED;
    }
}


// Get xPKI certificate path based on certType
const char* getXPKICertPath()  {
    //isXPKIUtilInitialized flag ensure p12 certs are extracted
    if( XPKI_UTILS_SUCCESS != isXPKIUtilInitialized ) {
        printf("%s(%d)%s:xPKI Util is not initialized \n",__FILE__, __LINE__,__FUNCTION__);
        return NULL;
    }

    if ( _certformat == P12 ) {
        if ( (_certtype == DYNAMIC) && ( true == checkFile(DynamicCertPath) ) )  {
            return DynamicCertPath;
        }

        if ((_certtype == STATIC) && ( true == checkFile(StaticCertPath) ) ) {
            return StaticCertPath;
        }
    } else if ( _certformat == TEXT ) {
        return xPKICert;
    }
}

// Get xPKI key path based on certType
const char* getXPKIKeyPath() {
    if( XPKI_UTILS_SUCCESS != isXPKIUtilInitialized ) {
        printf("%s(%d)%s:xPKI Util is not initialized \n",__FILE__, __LINE__,__FUNCTION__);
        return NULL;
    }
    if ( _certformat != P12 ) {
        printf("%s(%d)%s:Wrong cert format \n",__FILE__, __LINE__,__FUNCTION__);
        return NULL;
    }

    return xPKIKey;
}

// Get xPKI certificate password based on certType
const char* getXPKICertPassKey() {
    if( XPKI_UTILS_SUCCESS != isXPKIUtilInitialized ) {
        printf("%s(%d)%s:xPKI Util is not initialized \n",__FILE__, __LINE__,__FUNCTION__);
        return NULL;
    }

    if ( _certformat != P12 ) {
        printf("%s(%d)%s:Wrong cert format \n",__FILE__, __LINE__,__FUNCTION__);
        return NULL;
    }
    return certPassphrase;
}

//clear xpki cert and keys
xpkiUtilErrorCode clearXPKIData() {
    if( true == checkFile(xPKICert)) {
        if (remove(xPKICert) == 0) {
            return XPKI_UTILS_SUCCESS;
        } else {
            printf("%s(%d) Failed to delete cert %s\n", __FILE__, __LINE__, xPKICert);
            return FAILED_TO_DELETE_CERT;
        }
    }

    if( true == checkFile(xPKIKey)) {
        if (remove(xPKIKey) == 0) {
            return XPKI_UTILS_SUCCESS;
        } else {
            printf("%s(%d) Failed to delete key %s\n", __FILE__, __LINE__, xPKICert);
            return FAILED_TO_DELETE_KEY;
        }
    }
    isXPKIUtilInitialized = INIT_XPKI_UTILS_FAILED;
    isXPKIExtracted = false;
    return isXPKIUtilInitialized;
}


