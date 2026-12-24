/* fn_800F35AC: sets up what the map units need: the textures, the list of marks, the two texture buffers, the units
   themselves and the switches of what is drawn (proposed name: MapUnitInit; fn_800F3874 is its counterpart). */
#include "game/rE_800E5DE4/types.h"
#include "game/rE_800E5DE4/u_800F201C.h"
struct UD { u8 pad8[8]; u8 x8; };
struct Un {
    u16 x0;
    u16 x2;
    u8 pad4[0x1c - 4];
    f32 x1c, x20, x24;
    u8 pad28[0xc4 - 0x28];
    u16 xc4;
    u8 xc6;
    u8 padc7[0xd8 - 0xc7];
    s8 xd8, xd9;
    s16 xda;
    u32 xdc, xe0;
    u8 pade4[0xec - 0xe4];
    void* xec;
    u8 padf0[4];
    UD* xf4;
    u8 padf8[0x3f0 - 0xf8];
};
extern Un* lbl_804CB810;
extern "C" {
void* fn_8001D3B4(const char*);
int fn_8030585C(int, int, int, int, int);
void* fn_80079940(int, int);
void fn_8010E41C(u8*, int);
static inline Un* UAt(u8 id) { return id ? &lbl_804CB810[id - 1] : 0; }
void fn_800F35AC(void) {
    /*P*/
    int z;
    MarkList* p;
    int j;
    Un* u;
/*E*/
    u8 mask[0x10];
    lbl_804CB730 = fn_8001D3B4("zmap/common.tpl");
    p = new MarkList;
    lbl_804CB748 = p;
    p->Create(0x40);
    z = 0;
    lbl_804CB734 = fn_80079940(fn_8030585C(0x260, 0x1c0, 0x27, 0, 0), 0x40);
    lbl_804CB738 = fn_80079940(fn_8030585C(0x98, 0x70, 0, 0, 0), 0x40);
    fn_8010E41C(mask, 5);
    for (j = 1; j < 0xff; j++) {
        u = UAt(j);
        if (u->xec && mask[u->xf4->x8]) {
            u->xc4 = z;
            u->xc6 = 0x64;
            u->x2 = z;
            u->xda = -1;
            u->xd9 = -1;
            u->xd8 = -1;
            u->x1c = 0.0f;
            u->x20 = 0.0f;
            u->x24 = 0.0f;
            u->xe0 = z;
            u->x0 = z;
            u->x0 |= 0x3c0;
            u->xdc = z;
        }
    }
    lbl_804CB73C = 1;
    lbl_804CB73E = 1;
    lbl_804CB73D = 1;
    lbl_804CB73F = 1;
    lbl_804CB740 = 0;
    lbl_804CB741 = 0xff;
    lbl_804CB742 = 0;
    lbl_804CA4AC = 0x64;
}
}
