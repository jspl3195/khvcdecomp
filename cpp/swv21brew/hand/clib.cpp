/* clib.cpp - the C run-time routines zlib and libpng (C, compiled as in the C tree) call from the engine
   module: the BREW helper table's malloc / free (helper_malloc 0x01039598, helper_free 0x010398D0), the
   memcpy / memset thunks (0x01039DEC, 0x01039DF0, branches to swv_memcpy 0x010000F0 and swv_memset
   0x0100010C), swv_memcmp (0x01000080) and ARM's __rt_udiv / __rt_sdiv (swv_rt_udiv 0x010002C8,
   swv_rt_sdiv 0x010001F4: the quotient in r0, the remainder in r1; a zero divisor returned __rt_div0's
   value in the original, here the quotient 0 and the dividend as remainder). The C++ engine code itself
   uses operator new / delete, the compiler's memcpy / memset and the / and % operators (cpp/README.md
   "Run-time code"). The two-word results are common.h's uint64 / int64 structs (low word first). */
#include "../../rt/rt.hpp"

extern "C" {
struct WordPair { uint32 low; uint32 high; };          /* common.h uint64 */
struct SignedWordPair { uint32 low; int32 high; };     /* common.h int64 */

void *helper_malloc(uint32 size) { return (*g_pHelperFuncs->malloc)(size); }
void helper_free(void *p) { if (p != 0) (*g_pHelperFuncs->free)(p); }
void *thunk_swv_memcpy(void *destination, const void *source, uint32 byteCount) { return memcpy(destination, source, byteCount); }
void *thunk_swv_memset(void *destination, uint32 value, uint32 byteCount) { return memset(destination, (int)value, byteCount); }

int32 swv_memcmp(const uint8 *a, const uint8 *b, uint32 n)
{
    for (; n != 0; n--, a++, b++)
        if (*a != *b) return (int32)*a - (int32)*b;
    return 0;
}

WordPair swv_rt_udiv(uint32 divisor, uint32 dividend)
{
    WordPair r;
    if (divisor == 0) { r.low = 0; r.high = dividend; return r; }
    r.low = dividend / divisor; r.high = dividend % divisor;
    return r;
}

SignedWordPair swv_rt_sdiv(int32 divisor, int32 dividend)
{
    SignedWordPair r;
    if (divisor == 0) { r.low = 0; r.high = dividend; return r; }
    r.low = (uint32)(dividend / divisor); r.high = dividend % divisor;
    return r;
}
}
