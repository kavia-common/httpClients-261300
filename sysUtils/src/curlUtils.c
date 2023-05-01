/**
* If not stated otherwise in this file or this component's LICENSE
* file the following copyright and licenses apply:
*
* Copyright 2019 RDK Management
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
#include <unistd.h>
#include "openssl/conf.h"
#include "openssl/engine.h"
#include "openssl/opensslv.h"
#include "curlUtils.h"

#define MAX_LEN	128

int loadCurlSSLEngine()
{
#if OPENSSL_VERSION_NUMBER >=  0x1010109fL
        const char *engine_conf = NULL;
        char conf[MAX_LEN] = {'\0'};
        memset(conf, 0, sizeof(conf));

        if (access("/tmp/.SE051", F_OK) == 0)
        {
          strcpy(conf,"/usr/ssl/openssl_SE051.cnf");
        }
        else
        {
          strcpy(conf,"/usr/ssl/openssl_SE050.cnf");
        }
        /* Load custom openssl engine for secure element */
        engine_conf = conf;
        ENGINE *e;
        OPENSSL_INIT_SETTINGS* settings = OPENSSL_INIT_new();
        OPENSSL_INIT_set_config_file_flags(settings, CONF_MFLAGS_DEFAULT_SECTION);
        OPENSSL_INIT_set_config_filename(settings, engine_conf);
        OPENSSL_init_crypto(OPENSSL_INIT_LOAD_CONFIG, settings);
        OPENSSL_INIT_free(settings);
        const char *engine_id = "e4sss";
        e = ENGINE_by_id(engine_id);
        if (!e)
        {
          /* Engine isn't available */
          printf("Engine is not available\n");
          return 1;
        }
        if (!ENGINE_init(e)) {
          /* Engine couldn't initialise */
          printf("Cant load engine\n");
          ENGINE_free(e);
          return 1;
        }
        else
        {
          printf("Engine %s loaded successfully\n", engine_id);
          ENGINE_register_complete(e);
          ENGINE_free(e);
        }
        return 0;
#else
        return 1;
#endif
}

