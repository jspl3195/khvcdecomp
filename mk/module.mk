# Rules for one module. Parameters (set before $(eval $(call MODULE,name))):
#   name_OUT   the .mod file name
#   name_BASE  the link (and usual load) address
#   name_SRCS  the C++ sources (.cpp) or C sources (.c)
#   name_ASMS  assembly sources in rt/ besides rt/entry.S and rt/insn.S (every module gets those two)
#   name_LIBS  archives to link (built by their own Makefiles)

define MODULE
$(1)_OBJS := $$(patsubst %.cpp,$(BUILD)/$(1)/%.o,$$(patsubst %.c,$(BUILD)/$(1)/%.o,$$($(1)_SRCS))) \
             $$(patsubst rt/%.S,$(BUILD)/$(1)/%.o,rt/entry.S rt/insn.S $$($(1)_ASMS))
$(1)_ELF  := $(BUILD)/$(1).elf

$(1): $(BUILD)/$$($(1)_OUT)

$(BUILD)/$(1)/%.o: %.c
	@mkdir -p $$(dir $$@)
	@echo "  CC      $$<"
	$(Q)$(CC) $(CFLAGS) -c -o $$@ $$<

$(BUILD)/$(1)/%.o: %.cpp
	@mkdir -p $$(dir $$@)
	@echo "  CXX     $$<"
	$(Q)$(CXX) $(CXXFLAGS) -c -o $$@ $$<

$(BUILD)/$(1)/%.o: rt/%.S
	@mkdir -p $$(dir $$@)
	@echo "  AS      $$<"
	$(Q)$(AS) $(ASFLAGS) -c -o $$@ $$<

$(BUILD)/$(1).ld: ld/module.ld.in
	@mkdir -p $$(dir $$@)
	$(Q)sed 's/@BASE@/$$($(1)_BASE)/' $$< > $$@

$$($(1)_ELF): $$($(1)_OBJS) $$($(1)_LIBS) $(BUILD)/$(1).ld
	@echo "  LD      $$@"
	$(Q)$(LD) $(LDFLAGS) -T $(BUILD)/$(1).ld -Wl,-Map,$(BUILD)/$(1).map -o $$@ $$($(1)_OBJS) \
	    $$($(1)_LIBS) $(LDLIBS)
	$(Q)if [ -n "$$$$($(NM) -u $$@)" ]; then echo "undefined symbols in $$@:"; $(NM) -u $$@; exit 1; fi

$(BUILD)/$$($(1)_OUT): $$($(1)_ELF) tools/mkmod.py
	@echo "  MKMOD   $$@"
	@mkdir -p $$(dir $$@)
	$(Q)$(PYTHON) tools/mkmod.py $$< $$@

-include $$(patsubst %.o,%.d,$$($(1)_OBJS))
endef
