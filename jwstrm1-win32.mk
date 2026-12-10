
_CFLAGS = -O2 -Wall -Wextra -fno-strict-aliasing -fno-exceptions \
	-DDEBUG -fPIC -DJW_NO_LOG_LOC #-DNDEBUG -g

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
DLL = dll-win32
LIB = lib-win32
LDLIB = -Llib-win32
LD_C_LIBS = -lmman -lz
LD_CXX_LIBS = -lgcc -lgcc_s -lstdc++


CC = gcc
# C:/John_Wood/DevTools/w64devkit/bin/gcc
CXX = g++

all: $(DLL)/libjwstrm1.dll

$(JWSTRM1_BULID)/%.o: $(JWSTRM1_SRC)/%.cxx | $(JWSTRM1_BULID)
	$(CXX) -c -fPIC -o $@ $< $(CXXFLAGS) $(INCLUDE) $(CXX_INCLUDE) \
		-fvisibility=hidden \
		-fvisibility-inlines-hidden \
		-DJWSTRM_BUILD_DLL


JWSTRM1_SRC = $(SRC)/jwstrm1
JWSTRM1_BULID = $(BUILD)/jwstrm1

JWSTRM1_SRCS := $(wildcard $(JWSTRM1_SRC)/*.cxx)
JWSTRM1_OBJS := $(patsubst $(JWSTRM1_SRC)/%.cxx, $(JWSTRM1_BULID)/%.o, $(JWSTRM1_SRCS))

$(JWSTRM1_BULID)/%.o: $(JWSTRM1_SRC)/%.cxx | $(JWSTRM1_BULID)
	$(CXX) -c -fPIC -o $@ $< $(CXXFLAGS) $(INCLUDE) $(CXX_INCLUDE) \
		-fvisibility=hidden \
		-fvisibility-inlines-hidden \
		-DJWSTRM_BUILD_DLL

#	-DJWSTRM_PURE_INTERFACE


$(DLL)/libjwstrm1.dll: $(JWSTRM1_OBJS) | $(DLL)
	$(CXX) -shared $^ -o $@ $(LDFLAGS) $(LDLIB) $(LD_C_LIBS) $(LD_CXX_LIBS) \
		-Wl,--kill-at \
		-Wl,--out-implib,$(LIB)/libjwstrm1.dll.a \
		-Wl,--output-def,$(LIB)/libjwstrm1.dll.def

$(JWSTRM1_BULID):
	mkdir -p $@


clean:
	rm -rf build/*
