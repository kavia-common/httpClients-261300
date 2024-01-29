##########################################################################
# If not stated otherwise in this file or this component's LICENSE
# file the following copyright and licenses apply:
#
# Copyright 2024 RDK Management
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

USE_SYSUTILS = yes
USE_LIBSYSWRAPPER = yes

include ${RDK_PROJECT_ROOT_PATH}/utility/AppsRule.mak

INCPATH += ../include
CFLAGS += -I${INCPATH}
CFLAGS += -g -fPIC -Wall
CFLAGS += -DXCAM2

RELEASE_TARGET = libxPKIUtils.so
DEBUG_TARGET = libxPKIUtils_debug.so

XPKIUTIL_SRCS  = xPKIUtils.c

OBJS_XPKIUTIL = $(XPKIUTIL_SRCS:.c=.o)

RM = rm -f
all: $(RELEASE_TARGET) $(DEBUG_TARGET) install

$(RELEASE_TARGET): $(OBJS_XPKIUTIL)
	$(CXX) -shared $^ -o $@ -lrt
	$(STRIP) $(RELEASE_TARGET)

$(DEBUG_TARGET): $(OBJS_XPKIUTIL)
	$(CXX) -shared $^ -o $@ -lrt


%.o:%.c
	$(CC) -c $< $(CFLAGS)  -o $@
%.o:%.cpp
	$(CXX) -c $< $(CFLAGS)  -o $@

install:
	$(PLATFORM_BREAKPAD_BINARY) $(DEBUG_TARGET) > $(RELEASE_TARGET).sym
	sed -i "1s/$(DEBUG_TARGET)/$(RELEASE_TARGET)/" $(RELEASE_TARGET).sym
	mv -f $(RELEASE_TARGET).sym  $(PLATFORM_SYMBOL_PATH)
	echo "Debug symbol created for $(RELEASE_TARGET)"

uninstall:
	$(RM) -f $(RDK_PROJECT_ROOT_PATH)/sdk/fsroot/ramdisk/usr/lib/$(RELEASE_TARGET)

clean:
	${RM} ${RELEASE_TARGET} $(DEBUG_TARGET) ${OBJS_XPKIUTIL}

.PHONY: all clean

