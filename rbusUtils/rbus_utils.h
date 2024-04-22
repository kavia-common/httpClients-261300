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

#ifndef _RBUS_UTILS_H_
#define _RBUS_UTILS_H_

#include <rbus.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _rbusRowId
{
    uint32_t instNum;                          /** Instance number if given */
    char alias[RBUS_MAX_NAME_LENGTH];          /** Alias. if no alias not given */
} rbusRowId_t;

static rbusError_t rbusProperty_GetRowId(rbusProperty_t property, int tableLevel, rbusRowId_t* rowId)
{
    #define CHECK(P) if (!(P) || !*(P)) return RBUS_ERROR_INVALID_INPUT;
    const char SEP = '.';
    char const *name = rbusProperty_GetName(property);
    char const *last = name + strlen(name);
    char const *p;
    char const *p2;
    int level = 0;

    rowId->instNum = 0;
    rowId->alias[0] = 0;

    p = name;

    while (level <= tableLevel)
    {
        for (;;)
        {
            p = strchr(p, SEP);
            CHECK(p);
            ++p;
            CHECK(p);
            if ((*p >= '0' && *p <= '9') || *p == ']')
            {
                if (level == tableLevel)
                {
                    char buff[RBUS_MAX_NAME_LENGTH];
                    p2 = strchr(p, SEP);
                    if (!p2)
                        p2 = last;
                    if (p2 <= p)
                        return RBUS_ERROR_INVALID_INPUT;
                    strncpy(rowId->alias, p, p2-p);
                    rowId->alias[p2-p] = 0;
                    if (*p != '[')
                    {
                        rowId->instNum = atoi(rowId->alias);
                        rowId->alias[0] = 0;
                    }
                    printf("rbusProperty_GetRowId %d, %s", rowId->instNum, rowId->alias);
                    return RBUS_ERROR_SUCCESS;
                }
                else
                {
                    level++;
                    p = strchr(p, SEP);
                    CHECK(p);
                    p++;
                }
                break;
            }
        }
    }
    return RBUS_ERROR_INVALID_INPUT;
}

static bool rbusRowId_Equal(rbusRowId_t* rowId, uint32_t instNum, char const* alias)
{
    if (rowId->instNum && rowId->instNum == instNum)
        return true;
    else if (rowId->alias[0] && alias && strcmp(rowId->alias, alias) == 0)
        return true;
    return false;
}

static int strcmp_rbus(char const* str1, char const* str2, rbusRowId_t* rid)
{
    char const SEP = '.';
    char const* WC = ".*.";
    char const* p1 = str1;
    char const* p2 = str2;
    char const* wc;
    if (rid)
    {
        rid->instNum = 0;
        rid->alias[0] = '\0';
    }
    do
    {
        wc = strstr(p2, WC);
        if (wc)
        {
            int i = 0;
            int len = wc - p2;
            int rc;
            if ((rc = strncmp(p1, p2, len)) != 0)
                return rc;
            p1 += len;
            p2 = wc;
            if (*p1 != '.')
                return *p1 < *p2 ? -1 : 1;
            p2 += 3;
            p1++;
            if (*p1 == '[')
            {
                p1++;
                while (*p1 && *p1 != ']' && *p1 != '.')
                {
                    if (rid)
                        rid->alias[i++] = *p1;
                    p1++;
                }
                if (rid)
                    rid->alias[i] = '\0';
                if (*p1 != ']')
                    return -1;
                p1++;
                if (*p1 && *p1 != '.')
                    return -1;
                p1++;
            }
            else
            {
                char const* beg = p1;
                while (*p1 >= '0' && *p1 <= '9')
                {
                    if (rid)
                        rid->alias[i++] = *p1;
                    p1++;
                }
                if (rid)
                {
                    rid->alias[i] = '\0';
                    rid->instNum = atoi(rid->alias);
                    rid->alias[0] = '\0';
                }
                if (p1 == beg || (*p1 && *p1 != '.'))
                    return -1;
                p1++;
            }
            if (p1 == NULL)
                return -1;
        }
        else
        {
            return strcmp(p1, p2);
        }
    } while (wc);
    return 0;
}

static char* to_bool_representation(char* buf, size_t buflen)
{
    if (!strcmp(buf, "1") && buflen > 4)
        strcpy(buf, "true");
    else if (!strcmp(buf, "0") && buflen > 5)
        strcpy(buf, "false");
    return buf;
}

#ifdef __cplusplus
}
#endif

#endif
