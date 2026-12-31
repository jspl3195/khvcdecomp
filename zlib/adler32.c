/* zlib 1.1.4 adler32.c: compute the Adler-32 checksum of a data stream (Mark Adler).    From
   swv21brew.mod, reconstructed from its machine code: the banner of each function gives its address
   (see ../README.md). zlib 1.1.4 (C) 1995-2002 Jean-loup Gailly and Mark Adler, the zlib licence (see
   zlib/README.md). */
#include "zutil.h"


#define INTEGER_5552 0x000015B0   /* was DAT_0102cdf4 (word at 0x0102CDF4); integer 5552 */
#define INTEGER_65521 0x0000FFF1   /* was DAT_0102cdf8 (word at 0x0102CDF8); integer 65521 */

/* ==== 0x0102CC94  (file offset 0x2CC94)  adler32 ===================================================== */
/* zlib's adler32(adler, buf, len), from zlib's adler32.c (Mark Adler's checksum; starts from 1): the sums
   s1 (the low half) and s2 (the high half) kept modulo 65521 (BASE), reduced every 5552 bytes (NMAX) and
   the bytes taken 16 at a time (zlib's DO16, which the binary has unrolled) then one at a time; 1 for a
   NULL buf. The reductions are swv_rt_udiv (ARM's __rt_udiv: the quotient in r0, the remainder in r1,
   which the code keeps; its prototype gives the quotient, so the remainder is the value less quotient *
   65521). Used by the M3G loader's section checksums (swvM3GReader_Feed, swvM3GReader_UpdateChecksum), by
   zlib's inflate setup (inflateInit2_ passes its address, the word at 0x010311c0, as the check function)
   and by swvArchive_Open. Reached through thunk_adler32 (0x01039594). Evidence: 0x0102cc94 - 0x0102cdf0
   (`mov r5, r0, lsl #16` / `lsr #16`, `moveq r0, #1` / `beq`; `subs r12, r7, #0x1000` / `subcss r12, r12,
   #0x5b0` the NMAX test, `cmp r0, #0x10` / `bge` the 16-byte blocks; `bl 0x010002c8` / `mov r5, r1` and
   `mov r6, r1`; `orr r0, r5, r6, lsl #16`). */
uint32 adler32(uint32 adler,const uint8 *buf,uint32 len)

{
  uint32 s1 = adler & 0xffff;
  uint32 s2 = adler >> 16;
  uint32 checksum = 1;
  uint32 k;
  int32 i;

  if (buf != NULL) {
    while (len != 0) {
      k = len < INTEGER_5552 ? len : INTEGER_5552;
      len -= k;
      for (; k >= 16; k -= 16) {
        for (i = 0; i < 16; i++) {
          s1 += buf[i];
          s2 += s1;
        }
        buf += 16;
      }
      for (; k != 0; k--) {
        s1 += *buf++;
        s2 += s1;
      }
      s1 -= swv_rt_udiv(INTEGER_65521,s1).low * INTEGER_65521;
      s2 -= swv_rt_udiv(INTEGER_65521,s2).low * INTEGER_65521;
    }
    checksum = s1 | s2 << 16;
  }
  return checksum;
}
