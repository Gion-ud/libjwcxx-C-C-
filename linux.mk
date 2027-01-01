_CFLAGS = -O2 -Wall -Wextra -fno-strict-aliasing -fno-exceptions \
	-DDEBUG -fPIC -D_POSIX_C_SOURCE=200809L #-DNDEBUG -g

CFLAGS = $(_CFLAGS) -std=c11
CXXFLAGS = $(_CFLAGS) -std=c++14 -fno-rtti
LDFLAGS = -s #-Wl,--trace

INCLUDE = \
	-I/usr/include \
	-I/usr/local/include \
	-Ijwcxx-utils/include \
	-Ijwcxx-core/include \
	-Ijwcxx-core/src

SRC = jwcxx-core/src
BUILD = build
BIN = bin
LIB = lib
DLL = dll
LDLIB = -Llib
LD_C_LIBS = -lz
LD_CXX_LIBS = -lgcc -lgcc_s -lstdc++ -lfmt


CC = gcc
# C:/John_Wood/DevTools/w64devkit/bin/gcc
CXX = g++

all: $(DLL)/libjwcxx.so 

JW_SRC = $(SRC)/jw
JW_BULID = $(BUILD)/jw

JW_SRCS := $(wildcard $(JW_SRC)/*.c)
JW_OBJS := $(patsubst $(JW_SRC)/%.c, $(JW_BULID)/%.o, $(JW_SRCS))

$(JW_BULID)/%.o: $(JW_SRC)/%.c | $(JW_BULID)
	$(CC) -c -fPIC -o $@ $< $(CFLAGS) $(INCLUDE) \
		-fvisibility=hidden \
		-DJW_BUILD_DLL

JWOBJ_SRC = $(SRC)/jwobj
JWOBJ_BULID = $(BUILD)/jwobj

JWOBJ_SRCS := $(wildcard $(JWOBJ_SRC)/*.cxx)
JWOBJ_OBJS := $(patsubst $(JWOBJ_SRC)/%.cxx, $(JWOBJ_BULID)/%.o, $(JWOBJ_SRCS))

$(JWOBJ_BULID)/%.o: $(JWOBJ_SRC)/%.cxx | $(JWOBJ_BULID)
	$(CC) -c -fPIC -o $@ $< $(CXXFLAGS) $(INCLUDE) $(CXX_INCLUDE) \
		-fvisibility=hidden \
		-DJW_BUILD_DLL

$(DLL)/libjwcxx.so: $(JW_OBJS) $(JWOBJ_OBJS) | $(DLL)
	$(CXX) -shared $^ -o $@ $(LDFLAGS) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS)
	nm -D --defined-only dll/libjwcxx.so > $(LIB)/libjwcxx.so.exports.txt

exports:
	nm -D --defined-only dll/libjwcxx.so > $(LIB)/libjwcxx.so.exports.txt


$(JW_BULID) $(JWOBJ_BULID):
	mkdir -p $@

clean:
	rm -rf build/*

