/* The engine's setjmp / longjmp (the ARM C library's, 0x01000500, 0x01000524, 0x01000C24), instruction for
   instruction from the original module. swv21brew.c keeps their C listings for reading (swv_setjmp,
   swv_longjmp, rt_stack_postlongjmp) under #ifndef KHVC_ASM_RUNTIME: a compiler cannot produce them from
   C, since they save and restore the caller's registers, stack pointer and return address.

   The jump buffer is 11 words: r8, r9, fp, lr, r4 - r7, sl, sp, and the address after the setjmp's own
   `bl` to the next instruction (the hook of an absent weak routine in the library; kept, as the C
   comments it). longjmp restores sl and sp through rt_stack_postlongjmp (__rt_stack_postlongjmp) and
   returns from the setjmp call with val, or 1 when val is 0. */

        .syntax unified
        .arm
        .text

        .global swv_setjmp
        .type   swv_setjmp, %function
swv_setjmp:
        stmia   r0!, {r8, r9, fp, lr}
        stmia   r0!, {r4, r5, r6, r7}
        stmia   r0!, {sl, sp}
        push    {r0, lr}
        bl      1f
1:      pop     {r1, lr}
        stmia   r1!, {r0}
        mov     r0, #0
        mov     pc, lr
        .size   swv_setjmp, . - swv_setjmp

        .global swv_longjmp
        .type   swv_longjmp, %function
swv_longjmp:
        add     r8, r0, #44
        mov     r4, r1
        ldr     r0, [r8, #-4]!
        bl      1f
1:      ldmdb   r8!, {r0, r1}
        bl      rt_stack_postlongjmp
        movs    r0, r4
        moveq   r0, #1
        ldmdb   r8!, {r4, r5, r6, r7}
        ldmdb   r8, {r8, r9, fp, lr}
        mov     pc, lr
        .size   swv_longjmp, . - swv_longjmp

        .global rt_stack_postlongjmp
        .type   rt_stack_postlongjmp, %function
rt_stack_postlongjmp:
        push    {r0, r1}
        ldm     sp, {sl, sp}
        mov     pc, lr
        .size   rt_stack_postlongjmp, . - rt_stack_postlongjmp
