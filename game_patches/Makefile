# Builds the guest patches (see tools/build_patches.py, which sets DECOMP).
# DECOMP: a checkout of Mr-Wiseguy/banjo-tooie with lib/ultralib present.
TARGET = patches.elf
.DEFAULT_GOAL := $(TARGET)

CC      ?= clang
LD      ?= ld.lld
DECOMP  ?= ../build/patch-deps/banjo-tooie

CFLAGS   := -D_LANGUAGE_C -target mips -mips2 -mabi=32 -O2 -G0 -mno-abicalls -mno-odd-spreg -mno-check-zero-division \
			-fomit-frame-pointer -ffast-math -fno-unsafe-math-optimizations -fno-builtin-memset -fno-builtin \
			-Wall -Wextra -Wno-incompatible-library-redeclaration -Wno-unused-parameter -Wno-unknown-pragmas -Wno-unused-variable -Wno-missing-braces -Wno-unsupported-floating-point-opt
CPPFLAGS := -nostdinc -D_LANGUAGE_C -DMIPS -DBUILD_VERSION=VERSION_J -D_FINALROM -DF3DEX_GBI_2 \
			-I $(DECOMP)/include -I $(DECOMP)/lib/ultralib/include -I $(DECOMP)/src
LDFLAGS  := -nostdlib -T patches.ld -T syms.ld -Map patches.map --unresolved-symbols=ignore-all --emit-relocs

C_SRCS := $(wildcard *.c)
C_OBJS := $(C_SRCS:.c=.o)
C_DEPS := $(C_SRCS:.c=.d)

$(TARGET): $(C_OBJS) patches.ld syms.ld
	$(LD) $(C_OBJS) $(LDFLAGS) -o $@

$(C_OBJS): %.o : %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -MMD -MF $(@:.o=.d) -c -o $@

clean:
	rm -rf $(C_OBJS) $(TARGET) $(C_DEPS) patches.map patches.bin

-include $(C_DEPS)

.PHONY: clean
