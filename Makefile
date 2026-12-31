# khvcdecomp: builds the two BREW modules from the C listings.
#
#   make                 build/kh.mod and build/swv21brew.mod (needs the ARM cross compiler, see README)
#   make libz libpng     build/libz.a and build/libpng.a alone (zlib/, libpng/; swv21brew.mod links them)
#   make cpp             build/cpp/kh.mod and build/cpp/swv21brew.mod from the C++ rewrite (cpp/, see cpp/README.md)
#   make check           host syntax check of the C90 sources (no cross compiler needed)
#   make load-test       load each built module at a base other than its link base (tests/load_test.py)
#   make run-test        boot the game in khvcemu with the built modules, three mixes (tests/run_test.py)
#   make test-cpp        every per-function harness round against the C++ tree (tests/wrap_cpp.py; Windows
#                        python with unicorn, g++ -m32 through WSL: run it from Windows, see cpp/README.md)
#   make clean
#
# Variables: CROSS (default arm-none-eabi-), HOSTCC (default gcc), PYTHON (default python3; the tests need
# its unicorn package, run-test also khvcemu's numpy), V=1 for the full command lines.

include mk/toolchain.mk

MODULES  := kh_mod swv21brew
BUILD    := build

.PHONY: all cpp check load-test run-test test-cpp clean $(MODULES) kh_mod_cpp swv21brew_cpp
all: $(MODULES)
cpp: kh_mod_cpp swv21brew_cpp

# ---- the libraries the engine links --------------------------------------------------------------------
$(eval $(call LIBRARY,z,zlib))
$(eval $(call LIBRARY,png,libpng))

# ---- kh.mod -------------------------------------------------------------------------------------------
kh_mod_OUT   := kh.mod
kh_mod_BASE  := 0x00100000
kh_mod_SRCS  := kh_mod.c
kh_mod_ASMS  :=
kh_mod_LIBS  :=
$(eval $(call MODULE,kh_mod))

# ---- swv21brew.mod ------------------------------------------------------------------------------------
swv21brew_OUT  := swv21brew.mod
swv21brew_BASE := 0x01000000
swv21brew_SRCS := swv21brew.c
swv21brew_ASMS := rt/swv_vtables.S rt/setjmp.S
swv21brew_LIBS := $(BUILD)/libpng.a $(BUILD)/libz.a
$(eval $(call MODULE,swv21brew))

# ---- the C++ rewrite: build/cpp/kh.mod --------------------------------------------------------------
kh_mod_cpp_OUT  := cpp/kh.mod
kh_mod_cpp_BASE := 0x00100000
kh_mod_cpp_SRCS := $(wildcard cpp/kh_mod/*.cpp) cpp/rt/rt.cpp
kh_mod_cpp_ASMS :=
kh_mod_cpp_LIBS :=
$(eval $(call MODULE,kh_mod_cpp))

# ---- the C++ rewrite: build/cpp/swv21brew.mod (the engine's static vtables are the compiler's) ------
swv21brew_cpp_OUT  := cpp/swv21brew.mod
swv21brew_cpp_BASE := 0x01000000
swv21brew_cpp_SRCS := $(wildcard cpp/swv21brew/*.cpp) cpp/swv21brew/hand/clib.cpp cpp/rt/rt.cpp
swv21brew_cpp_ASMS := rt/setjmp.S
swv21brew_cpp_LIBS := $(BUILD)/libpng.a $(BUILD)/libz.a
$(eval $(call MODULE,swv21brew_cpp))

# ---- host checks --------------------------------------------------------------------------------------
check:
	$(HOSTCC) -std=c90 -pedantic -Wall -I. -fsyntax-only kh_mod.c
	$(HOSTCC) -std=c90 -pedantic -Wall -I. -fsyntax-only swv21brew.c
	for f in zlib/*.c libpng/*.c; do $(HOSTCC) -std=c90 -pedantic -Wall -I. -fsyntax-only $$f || exit 1; done

test-cpp:
	@for f in tests/wrap_cfg/k*.py; do echo "$$f: $$($(PYTHON) tests/wrap_cpp.py $$f 100 2>&1 | grep ' cases ')"; done

load-test: all
	$(PYTHON) tests/load_test.py $(BUILD)/kh.mod 0x00100000 0x01026191 0x00300000
	$(PYTHON) tests/load_test.py $(BUILD)/swv21brew.mod 0x01000000 0x0102bbfc 0x02400000

run-test: all
	$(PYTHON) tests/run_test.py --kh $(BUILD)/kh.mod --world
	$(PYTHON) tests/run_test.py --swv $(BUILD)/swv21brew.mod --world
	$(PYTHON) tests/run_test.py --kh $(BUILD)/kh.mod --swv $(BUILD)/swv21brew.mod --world

clean:
	rm -rf $(BUILD)
