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

#ifndef __PROVIDERS_CONFIG_PARAMS_H__
#define __PROVIDERS_CONFIG_PARAMS_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Creating and writing to a file - C++
#include <sys/stat.h>
#include <iostream>
#include <fstream>
#include <regex>
using namespace std;

#define MAX_BUFFER_SIZE 1024 // The maximum length of a line in config files should not exceed 1024
#define FILE_SIZE 8192
#define SIZE 512

#define EVOVIDEO_CONF_FILE "/opt/usr_config/videoconfig.xml"       /* path for EVO Video config file */

#ifdef WEBPACAMERA_PLATFORM_RPI
#define EVO_STREAM_CONFIG_FILE "/usr/bin/evo/bin/ems.conf"
#else
#define EVO_STREAM_CONFIG_FILE "/opt/usr_config/evo.conf"
#endif

#define OVERLAY_CONF_FILE "/opt/usr_config/overlay.conf"
#define NETSRVMGR_CONF_FILE "/opt/netsrvmgr.conf"
#define DEFAULT_NETSRVMGR_CONF_FILE "/etc/netsrvmgr.conf"

class configParams
{
    static void filePutContents(const string& name, const string& content, bool append = false) 
    {
        ofstream outfile;
        if (append)
            outfile.open(name.c_str(), ios_base::app);
        else
            outfile.open(name.c_str());
        outfile << content;
        outfile.close();
        return;
    }

    static bool exists (const string& filename) 
    {
        struct stat buffer;   
        return (stat (filename.c_str(), &buffer) == 0); 
    }

    static void createConfig(const string& filename)
    {
        char buffer[MAX_BUFFER_SIZE] = {'\0'};

        if(strcmp (EVOVIDEO_CONF_FILE, filename.c_str()) == 0 )
        {
            sprintf(buffer, "<?xml version=\"1.0\" ?>\n<MAP isArray=false name=videoconfig>\n");
        }
        else if(strcmp (NETSRVMGR_CONF_FILE, filename.c_str()) == 0 )
        {
            std::ifstream  src(DEFAULT_NETSRVMGR_CONF_FILE, std::ios::binary);
            std::ofstream  dst(NETSRVMGR_CONF_FILE, std::ios::binary);
            dst << src.rdbuf();
            return;
        }

        filePutContents(filename, buffer, false);
        return;
    }

    static int readFileContent(const string& filename, char* fileContent)
    {
        ifstream in(filename.c_str());
        string line, strValue;
        int ret = -1;

        if(in)
        {
            in.seekg(0, std::ios::end);
            size_t len = in.tellg();
            in.seekg(0);
            std::string contents(len + 1, '\0');
            in.read(&contents[0], len);
            const char* c = contents.c_str();
            strcpy(fileContent, c);
            ret = 0;
        }
        return ret;
    }

    static void writeContentToFile(const string& filename, const char* fileContent)
    {
        fstream ofs;
        ofs.open(filename.c_str(), ios::out | ios::trunc);
        ofs<<fileContent;
        ofs.close();
        return;
    }

    static int replaceValue(const string& filename, const char* name, const char* value)
    {
        char fileContent[FILE_SIZE] = {'\0'};
        if(0 != readFileContent(filename, fileContent))
            return -1;

        string subject(fileContent);
        char nameRegEx[SIZE] = {'\0'}, replaceNameValue[SIZE] = {'\0'};

        sprintf(nameRegEx, "%s=[^\\n]*[\\n]", name);
        sprintf(replaceNameValue, "%s=%s\n", name, value);

        regex re(nameRegEx);

        string result;
        regex_replace (back_inserter(result), subject.begin(), subject.end(), re, replaceNameValue);

        writeContentToFile(filename, result.c_str());
        return 0;
    }

    /*********** Priv Functions for XML configuration files - [Start] ************/

    static string getValueSubstr(std::string const& s)
    {
        std::string::size_type pos = s.find('<');
        if (pos != std::string::npos)
        {
            return s.substr(0, pos);
        }
        else
        {
            return s;
        }
    }

    static int replaceValueXml(const string& filename, const char* datatype, const char* name, const char* value)
    {
        char fileContent[FILE_SIZE] = {'\0'};
        if(0 != readFileContent(filename, fileContent))
            return -1;

        string subject(fileContent);
        char nameRegEx[SIZE] = {'\0'}, replaceNameValue[SIZE] = {'\0'};

        sprintf(nameRegEx, "<%s name=%s>[^<]+[<]", datatype, name);
        sprintf(replaceNameValue, "<%s name=%s>%s<", datatype, name, value);

        regex re(nameRegEx);

        string result;
        regex_replace (back_inserter(result), subject.begin(), subject.end(), re, replaceNameValue);

        writeContentToFile(filename, result.c_str());
        return 0;
    }

    static int addAttributeXml(const string& filename, const char* datatype, const char* name, const char* value)
    {
        char fileContent[FILE_SIZE] = {'\0'};
        if(0 != readFileContent(filename, fileContent))
            return -1;

        string subject(fileContent);
        char nameRegEx[SIZE] = {'\0'}, replaceNameValue[SIZE] = {'\0'};
        char buffer[MAX_BUFFER_SIZE] = {'\0'};

        sprintf(nameRegEx, "</MAP>");
        sprintf(buffer, "<%s name=%s>%s</%s>\n", datatype, name, value, datatype);
        sprintf(buffer, "%s</MAP>", buffer);

        regex re(nameRegEx);

        string result;
        regex_replace (back_inserter(result), subject.begin(), subject.end(), re, buffer);

        writeContentToFile(filename, result.c_str());
        return 0;
    }

    /*********** Priv Functions for XML configuration files - [End]   ************/

public:
    static bool getConfiguration(const string& filename, const char* name, char* value)
    {
        ifstream fin(filename.c_str());
        string line, strValue;
        bool bFound = false;
        char strNameEq[MAX_BUFFER_SIZE] = {'\0'};

        sprintf(strNameEq, "%s=", name);

        while( getline( fin, line ) ) 
        {
            if( line.find( strNameEq ) != string::npos ) // if found in line then
            {
                strValue = line.substr(line.find("=") + 1) ;            
                
                const char* c = strValue.c_str();
                strcpy(value, c);
                bFound = true;
                break;
            }
        }
        return bFound;
    }

    static void setConfiguration(const string& filename, const char* name, const char* value)
    {
        if( strcmp (NETSRVMGR_CONF_FILE, filename.c_str()) == 0 ) {
            if(exists(filename)) {
                unlink(filename.c_str());
            }

            std::ifstream  src(DEFAULT_NETSRVMGR_CONF_FILE, std::ios::binary);
            std::ofstream  dst(NETSRVMGR_CONF_FILE, std::ios::binary);
            dst << src.rdbuf();
        }

        if(!exists(filename))
        {
            createConfig(filename);
        }
        else
        {
            char prevValue[SIZE] = {'\0'};
            if(true == getConfiguration(filename, name, prevValue))
            {
                if(strcmp(prevValue, value) != 0)
                {
                    replaceValue(filename, name, value);
                }
                return;
            }
        }

        char buffer[MAX_BUFFER_SIZE] = {'\0'};
        sprintf(buffer, "%s=%s\n",name,value);

        filePutContents(filename, buffer, true);
        return;
    }

    /*********** Functions for XML configuration files - [Start] ************/

    static bool getConfigurationXml(const std::string& filename, const char* name, char* value)
    {
        ifstream fin(filename.c_str());
        string line, lineSubStr;
        char searchSubstr[MAX_BUFFER_SIZE] = {'\0'};
        bool bFound = false;

        sprintf(searchSubstr, "%s>", name);   //eg: substr will be like : quality_level>

        while( getline( fin, line ) )
        {
            if( line.find( name ) != string::npos ) //eg: line will be like: <UINT32 name=quality_level>3</UINT32>
            {
                lineSubStr = line.substr(line.find(searchSubstr) + strlen(searchSubstr)); //eg: lineSubStr will be like:  3</UINT32>
                string strValue = getValueSubstr(lineSubStr);
                
                strcpy(value, strValue.c_str());
                bFound = true;
                break;
            }
        }
        return bFound;
    }

    static void setConfigurationXml(const std::string& filename, const char* datatype, const char* name, const char* value)
    {
        char buffer[MAX_BUFFER_SIZE] = {'\0'};
        if(!exists(filename))
        {
            createConfig(filename);
            sprintf(buffer, "<%s name=%s>%s</%s>\n", datatype, name, value, datatype);
            sprintf(buffer, "%s</MAP>", buffer);
        }
        else
        {
            char prevValue[SIZE] = {'\0'};
            if(true == getConfigurationXml(filename, name, prevValue))
            {
                if(strcmp(prevValue, value) != 0)
                {
                    replaceValueXml(filename, datatype, name, value);
                }
                return;
            }
            addAttributeXml(filename, datatype, name, value);
        }

        filePutContents(filename, buffer, true);

        return;
    }

    /*********** Functions for XML configuration files - [End]   ************/
};

#endif
