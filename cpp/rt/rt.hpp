/*
 * rt.hpp - the run-time support of the C++ modules: what the compiler and the language need and the
 * original compiler's library provided (operator new / delete over the BREW helper table, memcpy and
 * memset, the pure-virtual trap), plus the instruction helpers of rt/insn.S and the IEEE routines the
 * fdlibm code calls (sqrt, remainder).
 */
#ifndef KHVC_RT_HPP
#define KHVC_RT_HPP

#include "../brew/brew.hpp"

typedef __SIZE_TYPE__ size_t;
#ifndef NULL
#define NULL 0
#endif

extern "C" {
/* The AEEHelperFuncs pointer: the word before the image (ld/module.ld.in puts it at __image_base - 4). */
extern AEEHelperFuncs *g_pHelperFuncs;
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int value, size_t n);
/* Privileged CPU instructions as functions (rt/insn.S), used by engine_memory_set_caching. */
uint32 cpsr_read(void);
void cpsr_write_control(uint32 value);
uint32 cp15_read_translation_base(void);
uint32 cp15_read_domain_access(void);
void cp15_write_domain_access(uint32 value);
int32 cp15_dcache_test_clean_invalidate(void);
void cp15_invalidate_data_tlb(uint32 address);
int software_interrupt(int number);
}

/* Non-throwing allocation: a failed `new T(...)` is a null pointer and no constructor runs, as the
   listing's `if (self == 0 && (self = helper_malloc(size)) == 0) return 0;` prologues did. */
void *operator new(size_t size) throw();
void *operator new[](size_t size) throw();
void operator delete(void *p) throw();
void operator delete[](void *p) throw();
inline void *operator new(size_t, void *where) throw() { return where; }

namespace Math {
    double fromWords(uint32 high, uint32 low);
    inline long long fromHalves(uint32 high, uint32 low) { return (long long)(((unsigned long long)high << 32) | low); }   /* r0:r1 -> a 64-bit integer */
    uint32 highWord(double x);
    uint32 lowWord(double x);
    float fabsf(float x);
    float floatFromBits(uint32 bits);   /* the float whose representation is `bits` (a register leftover the listing kept) */
    uint32 floatBits(float x);
    double ieeeSqrt(double x);          /* IEEE-754 sqrt, correctly rounded (fdlibm e_sqrt.c) */
    double fmod(double x, double y);    /* fdlibm e_fmod.c */
    double remainder(double x, double p); /* IEEE remainder, fdlibm e_remainder.c */
}

#endif /* KHVC_RT_HPP */
