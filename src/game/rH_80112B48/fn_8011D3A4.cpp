/* Terrain name text and battle terrain name lookup, 8011D39C, 8011D3A4. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/u_8011D17C.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the string pool of the file is .rodata (lbl_80368FB8) */
extern "C" {
extern int fn_8011B77C(void*, void*);
extern u8* fn_801116B8(Inv*);
extern char* fn_800D0864(void*);
extern u8* fn_80077064(const char*);
extern u16 fn_80109A2C(u8**);
#if TARGET_PC
extern FE10_PROTO ptr32<char> fn_80109A88(u8**);
#else
extern char* fn_80109A88(u8**);
#endif
extern int fn_80291188(const char*, const char*);
static inline u32 SH(const u8* s0) { const u8* p=s0; u32 h = 0; while ((s8)*p != 0) { h += *p; p++; h <<= 4; } return h; }
static inline u8 TerrainId(u32 h) {
    u32* d = lbl_80413098;
    int i;
    for (i = 0; i < 0xc7; i++) {
        if (h == *d) {
            switch (i) {
            case 0xb0:
            case 0xb6:
                return 0xb6;
            }
            return i;
        }
        d++;
    }
    return 0;
}
char* fn_8011D39C(void* p) {
    return fn_800D0864(*(void**)((u8*)p + 4));
}

#if !TARGET_PC
/* Pool end: "BattleSkyData" (+0x26) follows the strings of fn_8011D3A4, but no function of the DOL uses it: a later
   function that the link dropped must have made it. This dead helper (force_active off, dead-stripped; declared, so
   the TU generator keeps it) makes the four in order. */
void fe10_pool_order_8011D3A4(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_8011D3A4(const char** s) {
    s[0] = "BattleTerrIndex";
    s[1] = "bg\x96\x82\x96\x40"; /* "bg magic" */
    s[2] = "BattleTerrName";
    s[3] = "BattleSkyData";
}
#pragma pop
#endif

#pragma use_lmw_stmw on
char* fn_8011D3A4(char** t, const char* s) {
    int off;
    u8* p;
    int stride;
    int id;
    int ofs2;
    int cols;
    int rows;
    int row;
    int i;
    int k;
    u8* q1;
    u8* q2;
    id = TerrainId(SH((const u8*)*t));
    p = fn_80077064("BattleTerrIndex");
    cols = fn_80109A2C(&p);
    rows = fn_80109A2C(&p);
    cols += cols % 2;
    row = -1;
    if (s == 0 || *s == 0) {
        row = 0;
    } else {
        i = 0;
        stride = cols * 2 + 4;
        off = 0;
        for (; i < rows; i++) {
            q1 = p + off;
            if (fn_80291188(fn_80109A88(&q1), s) == 0) {
                row = i;
                break;
            }
            off += stride;
        }
        if (row < 0) {
            return (char*)"bg\x96\x82\x96\x40"; /* "bg magic" */
        }
    }
    ofs2 = row * (cols * 2 + 4);
    {u16* b = (u16*)(p + ofs2 + 4); q2 = (u8*)&b[id];}
    k = (s16)fn_80109A2C(&q2);
    if (k < 0) {
        q2 = p + ofs2 + 4;
        k = (s16)fn_80109A2C(&q2);
    }
    p = fn_80077064("BattleTerrName");
    p += k * 4;
    return fn_80109A88(&p);
}
}
