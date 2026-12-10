_CFLAGS = -O2 -Wall -Wextra -fno-strict-aliasing -fno-exceptions \
	-DDEBUG -fPIC #-DNDEBUG -g

CFLAGS = $(_CFLAGS) -std=c11
CXXFLAGS = $(_CFLAGS) -std=c++14 -fno-rtti
LDFLAGS = -s #-Wl,--trace

INCLUDE = -Iinclude -Isrc -Iinclude-win32 \
	-Ijwcxx/include -Ijwcxx/src -Ijwcxx/include-win32

CXX_INCLUDE = -IC:/John_Wood/DevTools/etl/etl-20.49.0/include


SRC = src
BUILD = build
TESTS = tests
BIN = bin-win32
LIB = lib-win32
DLL = dll-win32
LDLIB = -Llib-win32
LD_C_LIBS = -lmman -lz
LD_CXX_LIBS = -lgcc -lgcc_s -lstdc++


CC = gcc
# C:/John_Wood/DevTools/w64devkit/bin/gcc
CXX = g++

all: $(DLL)/libjwkv.dll 

JWKV_SRC = $(SRC)/jwkv
JWKV_BULID = $(BUILD)/jwkv

JWKV_SRCS := $(wildcard $(JWKV_SRC)/*.c)
JWKV_OBJS := $(patsubst $(JWKV_SRC)/%.c, $(JWKV_BULID)/%.o, $(JWKV_SRCS))

$(JWKV_BULID)/%.o: $(JWKV_SRC)/%.c | $(JWKV_BULID)
	$(CC) -c -fPIC -o $@ $< $(CFLAGS) $(INCLUDE) $(CXX_INCLUDE) \
		-fvisibility=hidden \
		-DJWSTRM_BUILD_DLL

$(DLL)/libjwkv.dll: $(JWKV_OBJS) | $(BIN)
	$(CXX) -shared $^ -o $@ $(LDFLAGS) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) \
		-Wl,--kill-at \
		-Wl,--out-implib,$(LIB)/libjwkv.dll.a \
		-Wl,--output-def,$(LIB)/libjwkv.dll.def

$(JWKV_BULID):
	mkdir -p $@

clean:
	rm -rf build/*

