# Rules for one static library built from a subdirectory (zlib/, libpng/). Parameters (set before
# $(eval $(call LIBRARY,name,dir))): the sources are every .c in dir; the archive is $(BUILD)/libname.a.
# The sources are compiled with the modules' CFLAGS and include their headers relative to the repository
# root (-I.), so "../common.h" and "../zlib/zlib.h" resolve from the subdirectory.

define LIBRARY
$(1)_LIB_SRCS := $$(wildcard $(2)/*.c)
$(1)_LIB_OBJS := $$(patsubst $(2)/%.c,$(BUILD)/$(2)/%.o,$$($(1)_LIB_SRCS))

$(BUILD)/$(2)/%.o: $(2)/%.c
	@mkdir -p $$(dir $$@)
	@echo "  CC      $$<"
	$(Q)$(CC) $(CFLAGS) -c -o $$@ $$<

$(BUILD)/lib$(1).a: $$($(1)_LIB_OBJS)
	@echo "  AR      $$@"
	$(Q)$(RM) $$@
	$(Q)$(AR) rcs $$@ $$^

lib$(1): $(BUILD)/lib$(1).a
.PHONY: lib$(1)

-include $$(patsubst %.o,%.d,$$($(1)_LIB_OBJS))
endef
