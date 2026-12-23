/* fn_80107DC4: draws a shop row: price scaled by k, right-aligned, then the
   item itself. The colour goes through a u8 by-value parameter, which keeps
   the narrowing at the draw call. */
#include "game/rP_80105B04/slot.h"

struct SlotColor { u8 r, g, b, a; };
extern "C" {
/* The colour of a slot without one of its own, read by the colour getters
   (fn_80108678, fn_80108774) and the item model (fn_8010830C). The first
   constant of this TU, in .sdata2 right before this function's 1.0f. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern SlotColor lbl_804CDC08;
#else
extern const SlotColor lbl_804CDC08;
const SlotColor lbl_804CDC08 = { 0x80, 0x80, 0x80, 0xFF };
#endif
extern char lbl_80367F40[];
extern u8 lbl_803CAB38[];
void fn_8007E154();
void fn_8007E174(int a, int b);
void fn_8007E164();
void fn_800CB278(s16 x, s16 y, u8 c, const char* fmt, ...);
int fn_80290DDC(char* buf, const char* fmt, ...);
int fn_800CA3DC(const char* s, int n, f32 k);
int fn_800626E0(void* game);
void fn_80107AE0(Slot* s, int a, int x, int y, int icon, char* nums);

/* Greys the price out when there is not enough gold. */
static inline u8 PriceCol(Slot* s, u8 c, f32 k) {
    int price = (int)(k * (f32)fn_80111074(s));
    if (fn_800626E0(lbl_803CAB38) < price) c = 0;
    return c;
}

#pragma use_lmw_stmw on
void fn_80107DC4(Slot* s, int a, int x, int y, f32 k) {
    char buf[0x10];
    s16 w;
    int c;
    if (s->item == 0) return;
    fn_8007E154();
    fn_8007E174(0, 0x13);
    fn_8007E164();
    fn_80290DDC(buf, lbl_80367F40 + 0x12, (int)(k * (f32)fn_80111074(s)));
    w = fn_800CA3DC(buf, -1, 1.0f);
    c = 0;
    if (a) c = 0x20;
    c = PriceCol(s, c, k);
    fn_800CB278(x + (0x12C - w), y, c, buf);
    fn_80107AE0(s, a, x, y, 1, (char*)1);
}
}
