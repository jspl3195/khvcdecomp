# Toolchain and flags shared by the modules.
#
# The originals were built with ARM ADS / RVCT (armcc) in ROPI mode. gcc has no ROPI, so the image is
# linked at its usual load address and made position independent by its entry stub (rt/entry.S), which
# fixes up the absolute words listed by tools/mkmod.py when the module is loaded elsewhere.
# KHVC_ASM_RUNTIME: the routines no compiler can produce from C (setjmp / longjmp) come from rt/setjmp.S;
# the C keeps their listings for reading.

CROSS   ?= arm-none-eabi-
CC      := $(CROSS)gcc
CXX     := $(CROSS)g++
AS      := $(CROSS)gcc
LD      := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
AR      := $(CROSS)ar
NM      := $(CROSS)nm
HOSTCC  ?= gcc
PYTHON  ?= python3

ARCHFLAGS := -march=armv5te -marm -mlittle-endian -mno-thumb-interwork -mfloat-abi=soft
CFLAGS    := $(ARCHFLAGS) -Os -std=c90 -pedantic -Wall -Wno-long-long \
             -ffreestanding -fno-builtin -nostdlib -fno-common -fno-strict-aliasing \
             -fno-tree-loop-distribute-patterns -fno-jump-tables \
             -ffunction-sections -fdata-sections -fno-asynchronous-unwind-tables -fno-unwind-tables \
             -MMD -MP -I. -DKHVC_ASM_RUNTIME
# The C++ tree (cpp/): C++98 freestanding, no exceptions, no RTTI, no standard library; the compiler's own
# soft-float and 64-bit helpers come from libgcc.
CXXFLAGS  := $(ARCHFLAGS) -Os -std=gnu++98 -Wall -Wno-invalid-offsetof -Wno-overloaded-virtual \
             -fno-exceptions -fno-rtti -fno-threadsafe-statics -fno-use-cxa-atexit \
             -ffreestanding -fno-builtin -nostdlib -fno-common -fno-strict-aliasing \
             -fno-tree-loop-distribute-patterns -fno-jump-tables \
             -ffunction-sections -fdata-sections -fno-asynchronous-unwind-tables -fno-unwind-tables \
             -MMD -MP -I. -DKHVC_ASM_RUNTIME
ASFLAGS   := $(ARCHFLAGS) -x assembler-with-cpp
LDFLAGS   := $(ARCHFLAGS) -nostdlib -nostartfiles -static -Wl,--emit-relocs -Wl,--no-warn-rwx-segments
LDLIBS    := -lgcc

ifeq ($(V),1)
Q :=
else
Q := @
endif

include mk/module.mk
include mk/lib.mk
