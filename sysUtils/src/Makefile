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

include ${RDK_PROJECT_ROOT_PATH}/utility/AppsRule.mak
#LDFLAGS = $(LIBFLAGS)

INCPATH += ../include

CFLAGS += -I${INCPATH}
CFLAGS += -g -fPIC -Wall
LDFLAGS := -lpthread
LDFLAGS += -L$(PROJ_ROOT)/share/libsccomm/bin -lsccomm
LDFLAGS += -L${PROJ_ROOT}/vendor/img/fs/shadow_root/usr/lib -lmxml
LDFLAGS += -L$(RDK_PROJECT_ROOT_PATH)/opensource/lib -lcurl
LDFLAGS_CU = -L$(RDK_PROJECT_ROOT_PATH)/opensource/lib -lssl -lcrypto

RELEASE_TARGET = libsysutils.so
DEBUG_TARGET = libsysutils_debug.so

RELEASE_CU_TARGET = libcurlutils.so
DEBUG_CU_TARGET = libcurltuils_debug.so

SYSUTIL_SRCS  = sysUtils.c connectivity_finder.c
CURLUTIL_SRCS = curlUtils.c

OBJS_SYSUTIL = $(SYSUTIL_SRCS:.c=.o)
OBJS_CURLUTIL = $(CURLUTIL_SRCS:.c=.o)

RM = rm -f
all: $(RELEASE_TARGET) $(DEBUG_TARGET) $(RELEASE_CU_TARGET) $(DEBUG_CU_TARGET) install

$(RELEASE_TARGET): $(OBJS_SYSUTIL)
	$(CXX) -shared $(LDFLAGS) $^ -o $@ -lrt
	$(STRIP) $(RELEASE_TARGET)

$(DEBUG_TARGET): $(OBJS_SYSUTIL)
	$(CXX) -shared $(LDFLAGS) $^ -o $@ -lrt

$(RELEASE_CU_TARGET): $(OBJS_CURLUTIL)
	$(CXX) -shared $(LDFLAGS) $(LDFLAGS_CU) $^ -o $@ -lrt
	$(STRIP) $(RELEASE_CU_TARGET)

$(DEBUG_CU_TARGET): $(OBJS_CURLUTIL)
	$(CXX) -shared $(LDFLAGS) $(LDFLAGS_CU)  $^ -o $@ -lrt

%.o:%.c
	$(CC) -c $< $(CFLAGS)  -o $@
%.o:%.cpp
	$(CXX) -c $< $(CFLAGS)  -o $@

install:
	$(PLATFORM_BREAKPAD_BINARY) $(DEBUG_TARGET) > $(RELEASE_TARGET).sym
	sed -i "1s/$(DEBUG_TARGET)/$(RELEASE_TARGET)/" $(RELEASE_TARGET).sym
	mv -f $(RELEASE_TARGET).sym  $(PLATFORM_SYMBOL_PATH)
	echo "Debug symbol created for $(RELEASE_TARGET)"
	$(PLATFORM_BREAKPAD_BINARY) $(DEBUG_CU_TARGET) > $(RELEASE_CU_TARGET).sym
	sed -i "1s/$(DEBUG_CU_TARGET)/$(RELEASE_CU_TARGET)/" $(RELEASE_CU_TARGET).sym
	mv -f $(RELEASE_CU_TARGET).sym $(PLATFORM_SYMBOL_PATH)
	echo "Debug symbol created for $(RELEASE_CU_TARGET)"

uninstall:
	$(RM) -f $(RDK_PROJECT_ROOT_PATH)/sdk/fsroot/ramdisk/usr/lib/$(RELEASE_TARGET)
	$(RM) -f $(RDK_PROJECT_ROOT_PATH)/sdk/fsroot/ramdisk/usr/lib/$(RELEASE_CU_TARGET)
clean:
	${RM} ${RELEASE_TARGET} $(DEBUG_TARGET) ${OBJS_SYSUTIL} ${OBJS_CURLUTIL} $(RELEASE_CU_TARGET) $(DEBUG_CU_TARGET)

.PHONY: all clean

