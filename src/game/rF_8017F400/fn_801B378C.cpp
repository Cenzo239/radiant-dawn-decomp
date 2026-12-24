#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036DCE0) */
extern "C" {
/* Scaffolding, not game code: the pool offsets of the strings of the unit's other functions. */
#pragma push
#pragma force_active off
void StringPool_801B378C(const char** p) {
    p[0] = "TUT_CHAPTER";
    p[1] = "TUT_CATEGORY";
    p[2] = "TUT_INITIAL";
    p[3] = "TUT_DATA";
    p[4] = "MH_TUT_CHAPTER_TAB";
    p[5] = "MH_TUT_CATEGORY_TAB";
    p[6] = "MH_TUT_INITIAL_TAB";
    p[7] = "MH_TUT_TAG";
    p[8] = "MH_TUT_ITEM";
    p[9] = "SFX_SYS_CANCEL1";
    p[10] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[11] = "SFX_SYS_MISS1";
    p[12] = "SFX_SYS_SELECT3";
    p[13] = "AllPush";
    p[14] = "AllPop";
    p[15] = "Startup";
    p[16] = "MapReload";
    p[17] = "UnitDispReload";
    p[18] = "MapUpdate";
    p[19] = "TutEntryCommon";
    p[20] = "ComebackFunc";
}
#pragma pop

struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
extern void fn_801B2150(void);
extern void fn_801B3688(void);
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern void* fn_80006A0C(void*, int);
extern const u8* fn_800CD204(int);
extern void fn_801BC88C(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern const char* fn_800D0864(const char*);
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
extern void fn_801C6D9C(const char*, int, int, int);
extern void fn_80179A84(void*);

void fn_801B378C(void) {
    C4 c;
    C4 t;
/*P*/
    u16 h;
    u16 w;
    const char* s;
/*E*/
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E4E4(0.0f, 0.0f, 150.0f, 1.0f);
    fn_8007E164();
    {
    TexH** q = (TexH**)fn_80006A0C(lbl_804CB9BC->arch, 0);
    w = (*q)->x2;
    h = (*q)->x0;
    const u8* cp = fn_800CD204(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF;
    q = (TexH**)fn_80006A0C(lbl_804CB9BC->arch, 0);
    {
    f32 x = 0.0f;
    u16 tw = (*q)->x2, th = (*q)->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB9BC->arch, 0, &t, 0x11, 0, x, x, x + w, x + h, x, x, tw, th);
    }
    }
    {
    s = fn_800D0864("MT_EX");
    fn_801BCA5C(-1.0f);
    fn_801BCA94();
    fn_800CB3A8(0.8f, 0.0f, 0x1D8 - fn_800CA3DC(s, -1, 1.0f) / 2, 0x1E, 0x37, 1, 0, s);
    fn_801BCA5C(1.0f);
    fn_801B2150();
    fn_801B3688();
    switch (lbl_804CB9BC->x28) {
    case 2: s = fn_800D0864("MT_CAP_ITEM"); break;
    case 1: s = fn_800D0864("MT_CAP_TAG"); break;
    case 0: s = fn_800D0864("MT_CAP_TAB"); break;
    }
    }
    fn_801BCA5C(-7.0f);
    fn_801C6D9C(s, 0xFF, 0xFF, 0);
    fn_801BCA5C(7.0f);
    fn_80179A84(lbl_804CB9BC->bar);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}
}
