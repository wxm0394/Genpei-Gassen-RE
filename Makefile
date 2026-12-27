# NOTE: CMakeLists.txt is the primary build system (see README/CMakeLists).
# This Makefile is kept as a thin convenience wrapper for the vendored SDL2.
CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2 -Iinclude -Ithird_party/include/SDL2
LDFLAGS ?= -Lthird_party/lib -Wl,-rpath,'$$ORIGIN/../third_party/lib' -lSDL2

SRCS = $(wildcard src/*.c) $(wildcard src/pcode_decomp/*.c)
OBJS = $(SRCS:.c=.o)
TARGET = bin/yphz_engine
NATIVE_TARGET = bin/yphz_engine_native
NATIVE_VM_OBJ = bin/vm38cd_native_only.o
NATIVE_OBJS = $(filter-out src/vm38cd.o,$(OBJS)) $(NATIVE_VM_OBJ)

all: $(TARGET)

bin:
	mkdir -p bin

$(TARGET): bin $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	@echo "[+] Built $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS) $(TARGET) bin

dist:
	bash tools/package_linux_release.sh

$(NATIVE_VM_OBJ): src/vm38cd.c | bin
	$(CC) $(CFLAGS) -DVM38CD_DISABLE_INTERPRETER -c $< -o $@

native-only: bin $(NATIVE_OBJS)
	$(CC) $(NATIVE_OBJS) $(LDFLAGS) -o $(NATIVE_TARGET)
	@echo "[+] Built $(NATIVE_TARGET) (pure native C, VM38CD interpreter compiled out)"

.PHONY: all clean bin dist native-only
