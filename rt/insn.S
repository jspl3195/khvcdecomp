/* The CPU instructions the C calls as functions (common.h): the `svc` trap and the status-register and
   cp15 (MMU / cache) accesses of engine_memory_set_caching (kh_mod.c), swv_RestoreSectionCaching and
   swv_SetSectionWriteBack (swv21brew.c). In the originals each is one inline instruction; here each is
   that instruction followed by a return. ARM926EJ-S. */

        .syntax unified
        .arm
        .text

/* int software_interrupt(int number): the semihosting trap. Every call passes 0x123456, the ARM
   semihosting number, which must be an immediate: r0 (the operation) and r1 (its block) are as the
   caller left them, the result stays in r0. */
        .global software_interrupt
        .type   software_interrupt, %function
software_interrupt:
        svc     0x123456
        bx      lr
        .size   software_interrupt, . - software_interrupt

        .global cpsr_read
        .type   cpsr_read, %function
cpsr_read:
        mrs     r0, cpsr
        bx      lr
        .size   cpsr_read, . - cpsr_read

        .global cpsr_write_control
        .type   cpsr_write_control, %function
cpsr_write_control:
        msr     cpsr_c, r0
        bx      lr
        .size   cpsr_write_control, . - cpsr_write_control

        .global cp15_read_translation_base
        .type   cp15_read_translation_base, %function
cp15_read_translation_base:
        mrc     p15, 0, r0, c2, c0, 0
        bx      lr
        .size   cp15_read_translation_base, . - cp15_read_translation_base

        .global cp15_read_domain_access
        .type   cp15_read_domain_access, %function
cp15_read_domain_access:
        mrc     p15, 0, r0, c3, c0, 0
        bx      lr
        .size   cp15_read_domain_access, . - cp15_read_domain_access

        .global cp15_write_domain_access
        .type   cp15_write_domain_access, %function
cp15_write_domain_access:
        mcr     p15, 0, r0, c3, c0, 0
        bx      lr
        .size   cp15_write_domain_access, . - cp15_write_domain_access

/* int32 cp15_dcache_test_clean_invalidate(void): nonzero when the data cache is all clean (Z set). */
        .global cp15_dcache_test_clean_invalidate
        .type   cp15_dcache_test_clean_invalidate, %function
cp15_dcache_test_clean_invalidate:
        mrc     p15, 0, r15, c7, c14, 3
        moveq   r0, #1
        movne   r0, #0
        bx      lr
        .size   cp15_dcache_test_clean_invalidate, . - cp15_dcache_test_clean_invalidate

        .global cp15_invalidate_data_tlb
        .type   cp15_invalidate_data_tlb, %function
cp15_invalidate_data_tlb:
        mcr     p15, 0, r0, c8, c6, 0
        bx      lr
        .size   cp15_invalidate_data_tlb, . - cp15_invalidate_data_tlb
