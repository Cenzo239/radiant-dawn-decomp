/* video.cpp: screen adjust menu setup. Names guessed. */
#include "game/rJ_800799AC/vi_adjust.h"
#include "game/rJ_800799AC/video.h"

struct RenderMode {
    u8 pad0[0xA];
    s16 viXOrigin;   /* 0x0A */
    s16 viYOrigin;   /* 0x0C */
    u8 pad[0x32 - 0xE];
    u8 vfilter[7];   /* 0x32 */
};
struct G1BC8 { u8 pad[0x1BC8]; s8 lang; };

extern "C" {
RenderMode* fn_802356AC(void);
int fn_801D09F0(void);
G1BC8* fn_8024BC94(void);
void fn_800068A0(void**, const char*);
void* fn_80078CCC(int, const char*, int);
void* fn_8017948C(void*, int);
void fn_801791D8(void*, int);
void fn_801791D0(void*, f32);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_80381300[][2];
extern char lbl_804CA440[8]; /* "", shared with other units */
#else
#pragma pool_strings off /* the names are objects of their own, before the string pool of the file */
#pragma readonly_strings on
/* The picture behind the menu, by language and by shape of the screen (4:3, 16:9). fn_8008CEC8 starts to load it. */
const char* lbl_80381300[6][2] = {
    {"window/monitor/monitor.cms", "window/monitor/monitor_en.cms"},    /* Japanese */
    {"window/monitor/monitor_en.cms", "window/monitor/monitor_en.cms"}, /* English */
    {"window/monitor/monitor_de.cms", "window/monitor/monitor_de.cms"}, /* German */
    {"window/monitor/monitor_fr.cms", "window/monitor/monitor_fr.cms"}, /* French */
    {"window/monitor/monitor_es.cms", "window/monitor/monitor_es.cms"}, /* Spanish */
    {"window/monitor/monitor_it.cms", "window/monitor/monitor_it.cms"}, /* Italian */
};

/* Empty file name that the arrows' operator new gives the allocator, the string of an inline function that the units
 * 80175E7C, 801945C0 and 801B5EB4 have too: one copy for all. It stands behind the strings of fn_8008C300.cpp. */
#pragma push
#pragma explicit_zero_data on /* zeros, but initialised: .sdata, not .sbss */
char lbl_804CA440[8] = "";
#pragma pop
#endif

void fn_8008CD0C(AdjProc* p) {
    int i;
    RenderMode* rm = fn_802356AC();
    if (lbl_804CA3D0 < 0 || lbl_804CA3D2 < 0) {
        lbl_804CA3D0 = rm->viXOrigin;
        lbl_804CA3D2 = rm->viYOrigin;
        lbl_804CA3D4 = 0;
        for (i = 0; i < 7; i++) {
            lbl_804CA3D4 += rm->vfilter[i];
        }
        p->dirty = 0;
    }
    {
        int wide = fn_801D09F0();
        fn_800068A0(&p->img, lbl_80381300[fn_8024BC94()->lang][wide]);
    }
    for (i = 0; i < 3; i++) {
        void* m = fn_80078CCC(100, lbl_804CA440, 0);
        if (m) {
            m = fn_8017948C(m, 2);
        }
        p->arrow[i] = m;
        fn_801791D8(m, 2);
        fn_801791D0(p->arrow[i], 5.0f);
    }
}
}
