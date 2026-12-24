/*
 * fn_8017F4C8: exact. LZ77 decompress, GBA BIOS format: type byte 0x10, 24-bit little-endian size, then flag
 * bytes (high bit first) that pick a literal byte or a two-byte token: length - 3 in the high four bits,
 * distance - 1 in the other twelve. Returns the number of bytes written, 0 when the type byte is not 0x10.
 * Proposed name: LZ77_Decompress. The only caller is the decompression thread, fn_8017FC60.
 *
 * Shape note: it matches only when an earlier function of the file uses a parameter. As the first function of
 * its file, MWCC schedules `start = dst` after the header check, and data[0] moves from r5 to r0 (6 words).
 * fn_8017F658, the size getter next to it in the unit, stands in for that earlier function here; its home is
 * fn_8017F400.c. In address order it is also exact with fn_8017F37C earlier in the same file, while the
 * functions in between (0x8017F3F0..0x8017F4C8) are not enough.
 */
#include "game/rF_8017F400/types.h"

/* LZ77 header: decompressed size */
int fn_8017F658(u8* src)
{
    int size;
    if (src[0] != 0x10) {
        return 0;
    }
    size = src[1] + (src[2] << 8);
    size += src[3] << 16;
    return size;
}

int fn_8017F4C8(u8* data, u8* dst)
{
    u8* start = dst;
    s8 flags;
    s8 bits = 0; /* flag bits left */
    int size;
    const u8* src;

    if (data[0] != 0x10) {
        return 0;
    }
    src = data;
    size = src[1] + (src[2] << 8);
    size += src[3] << 16;
    src += 4;
    for (;;) {
        if (size == dst - start) break;
        if (bits == 0) {
            flags = *src++;
            bits = 8;
        }
        if (flags >= 0) {
            *dst++ = *src++;
        } else {
            u8 b0;
            u8* p;
            int len;
            int ofs;
            int i;
            b0 = *src++;
            len = ((b0 & 0xF0) >> 4) + 3;
            b0 = b0 & 0xF;
            ofs = b0 << 8;
            ofs += *src++;
            p = dst - ofs - 1;
            for (i = 0; i < len; i++) {
                *dst++ = *p++;
            }
        }
        flags <<= 1;
        bits--;
    }
    return dst - start;
}
