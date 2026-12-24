/* fn_8019F5E8: file menu sound fade; fn_8019FD1C: destructor of CardData as its class table (lbl_80388858) names it. */
#include "game/rF_8017F400/u_801945C0.h"
extern "C" {
class Snd { public: virtual void v08(); virtual void v0C(); virtual int v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(int); virtual void v28(int); };
typedef struct Fm { u8 pad[0x14]; u8 x14; } Fm;
extern Fm* lbl_804CB934;
extern int fn_800CD4DC(void);
extern Snd* fn_8024F3FC(int);
extern void fn_80250D64(int, f32, f32);
extern void fn_80079210(void*);
void fn_8019F5E8(void) {
    f32 v = 500.0f;
    switch (lbl_804CB934->x14) {
    case 5:
    case 0:
        if (fn_800CD4DC() != 0x1e) {
            Snd* s = fn_8024F3FC(3);
            if (s && s->v10()) {
                int k = fn_800CD4DC();
                switch (k) {
                case 0x1f: case 0x20: case 0x21:
                    v = 1500.0f;
                    s->v24(0x5dc);
                    break;
                default:
                    s->v28(0xfa);
                    break;
                }
            }
        }
        break;
    }
    fn_80250D64(6, 1.0f, v);
}
CardData* fn_8019FD1C(CardData* s, int del) {
    if (s) {
        s->buf.~MemWriter();
        if (del > 0) fn_80079210(s);
    }
    return s;
}
}
