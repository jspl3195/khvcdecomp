# zlib: built by the repository's Makefile (mk/lib.mk) into ../build/libz.a with the modules' flags.
# This file only forwards to it, so `make` works here too.
.PHONY: all clean
all:
	$(MAKE) -C .. libz
clean:
	$(RM) -r ../build/zlib ../build/libz.a
