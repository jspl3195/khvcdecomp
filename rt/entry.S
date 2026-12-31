/* The module's entry stub: the first instruction of the image, called by BREW (and khvcemu) as
   AEEMod_Load(IShell *, AEEHelperFuncs *, IModule **).

   The originals were built position independent (ADS ROPI). gcc has no ROPI, so this stub does the
   fix-up itself when the module was not loaded at its link address: tools/mkmod.py appends to the image
   the offsets of every word holding an absolute address (literal pools, function-pointer tables) and
   fills reloc_offset / reloc_count below; the stub adds (load base - link base) to each of them, once,
   then continues into the C AEEMod_Load with its arguments untouched.

   The literal for __image_base is the one absolute word that must not be fixed up (it is how the
   delta is computed); mkmod.py skips the relocations of this section. */

        .syntax unified
        .arm
        .section .text.entry, "ax", %progbits
        .global _mod_entry
        .type   _mod_entry, %function
_mod_entry:
        push    {r0-r4, lr}
        ldr     r4, reloc_done
        cmp     r4, #0
        bne     2f
        adr     r0, _mod_entry          /* r0 = where the module really is */
        ldr     r1, =__image_base       /* r1 = where it was linked */
        subs    r1, r0, r1              /* r1 = the difference to add */
        beq     2f
        ldr     r2, reloc_offset        /* the table of words to fix up, as an offset from the base */
        ldr     r3, reloc_count
        add     r2, r2, r0
1:      subs    r3, r3, #1
        bmi     2f
        ldr     r4, [r2], #4            /* offset of the next word from the base */
        ldr     lr, [r0, r4]
        add     lr, lr, r1
        str     lr, [r0, r4]
        b       1b
2:      mov     r4, #1
        adr     r0, reloc_done
        str     r4, [r0]
        pop     {r0-r4, lr}
        b       AEEMod_Load
        .size   _mod_entry, . - _mod_entry

        .global reloc_offset
        .global reloc_count
        .global reloc_done
reloc_offset:   .word   0               /* filled by tools/mkmod.py */
reloc_count:    .word   0               /* filled by tools/mkmod.py */
reloc_done:     .word   0
        .ltorg
        .global _mod_entry_end
_mod_entry_end:                         /* mkmod.py skips the relocations before this point */
