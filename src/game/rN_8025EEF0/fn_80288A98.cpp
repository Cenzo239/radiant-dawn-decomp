/* Staff roll: setup */
#include "game/rN_8025EEF0/staffroll.h"

extern "C" {

void* fn_8001D3B4(const char* s);
u8* fn_8024BCA0(void);
const char* fn_800D0DBC(const char* s);
int fn_8029191C(const char* s);
int* fn_80077064(const char* s);

struct Roll {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[7];
    u8 m38;
    u8 pad39;
    s16 m3A;
    int m3C, m40, m44, m48, m4C, m50;
    void* m54;
    s16 m58;
    u8 pad5A[6];
    s16 m60;
    u8 pad62[2];
    f32 m64;
    s16 m68;
    u8 pad6A[6];
    s64 m70;
    u8 pad78[0xC];
    void* m84;
    void* m88;
    u8 pad8C[0xC];
    u16 m98;
    u8 pad9A[2];
    int* m9C;
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_80392DC8[][2];
#else
void fn_802889D8(void);
void fn_80288A2C(void* p);
void fn_80288A98(Roll* r);
void fn_80288DE8(void* p);
void fn_80288E90(void* p);
void fn_8028905C(void* p);
void fn_80289214(void* p);
void fn_8028A070(void* p);
void fn_8028A3F8(void* p);
void fn_8028A45C(void* p);
void fn_80068C58(void);     /* volume of sound channel 2 down: the map is hidden */
void fn_80068C08(void);     /* and up again */

#pragma push
#pragma pool_strings off
#pragma readonly_strings on
/* The archives of the staff roll by language (save data +0x1BC8); [1] = widescreen */
const char* lbl_80392DC8[7][2] = {
    {"window/staffroll.cms", "window/staffroll_w_en.cms"},
    {"window/staffroll_en.cms", "window/staffroll_w_en.cms"},
    {"window/staffroll_de.cms", "window/staffroll_w_de.cms"},
    {"window/staffroll_fr.cms", "window/staffroll_w_fr.cms"},
    {"window/staffroll_es.cms", "window/staffroll_w_es.cms"},
    {"window/staffroll_it.cms", "window/staffroll_w_it.cms"},
    {"window/staffroll_en.cms", "window/staffroll_w_en.cms"},
};
/* The script of the process (fn_8028A4C0 starts it): load the archive and wait for it, set up, show the title and the roll
   (start pressed: on to label 1), then the copyright lines, fade out. The commands: 0x2003 name, 0x200F call, 0x2004
   callback at the end, 0x100A wait a frame, 0x1001 label, 0x201A call every frame until fn_80083B78, 0x2005 callback of
   every frame (the drawing), 0x1104 wait for the fade, 0x2102 fade in (2) or out (3) in the given time (ms). */
void* lbl_80392E00[38] = {
    (void*)0x2003, (void*)"StaffRollProc", (void*)0x200F, (void*)fn_80068C58, (void*)0x2004, (void*)fn_80288DE8,
    (void*)0x100A, (void*)0x1001, (void*)0x200F, (void*)fn_802889D8, (void*)0x201A, (void*)fn_80288A2C,
    (void*)0x200F, (void*)fn_80288A98, (void*)0x2005, (void*)fn_80289214, (void*)0x1104, (void*)0x22102, 0, (void*)0x1104,
    (void*)0x201A, (void*)fn_8028A45C, (void*)0x201A, (void*)fn_80288E90, (void*)0x201A, (void*)fn_8028A070,
    (void*)0x201A, (void*)fn_8028A3F8,
    (void*)0x11001, (void*)0x201A, (void*)fn_8028905C,
    (void*)0x21001, (void*)0x32102, (void*)0x7D0, (void*)0x1104, (void*)0x200F, (void*)fn_80068C08, 0,
};
#pragma pop
#endif

void fn_80288A98(Roll* r) {
/*P*/
    int i;
    s64 total;
    s8 lang;
/*E*/
    lang = fn_8024BC94()[0x1BC8];
    r->m54 = fn_8001D3B4(lbl_80392DC8[lang][fn_801D09F0()]);
    {
        u8* sv = fn_8024BCA0();
        if (sv[0x34] >= 2) {
            r->m38 = 1;
        } else {
            r->m38 = 0;
        }
        if (sv[0x34] >= 2) {
            if (staffRollErlanAlive()) {
                r->m30 = 1;
                if ((s8)fn_8024BC94()[0x1BC8] == 0) {
                    r->m58 = -20;
                } else {
                    r->m58 = 0;
                }
                goto done;
            }
        }
        r->m30 = 0;
    }
done:
    {
        r->m84 = fn_80075D78(fn_800D0DBC("ending.m"));
        r->m88 = fn_80075D78("StaffRollData.bin");
        if (r->m30 == 0) {
            r->m98 = fn_8029191C(fn_800D0864("MED_STAFFROLL_LINES"));
            r->m3C = *fn_80077064("LBL_STAFFROLL_SOUND1A");
            r->m40 = *fn_80077064("LBL_STAFFROLL_SOUND1B");
            r->m44 = *fn_80077064("LBL_STAFFROLL_SND_BEGIN1");
            r->m48 = *fn_80077064("LBL_STAFFROLL_SNDOUT_BEGIN1");
            r->m4C = *fn_80077064("LBL_STAFFROLL_SNDOUT_TIME1");
            r->m50 = *fn_80077064("LBL_STAFFROLL_SNDNEXT1");
        } else {
            r->m98 = fn_8029191C(fn_800D0864("MED_STAFFROLL_LINES"));
            r->m3C = *fn_80077064("LBL_STAFFROLL_SOUND2A");
            r->m40 = *fn_80077064("LBL_STAFFROLL_SOUND2B");
            r->m44 = *fn_80077064("LBL_STAFFROLL_SND_BEGIN2");
            r->m48 = *fn_80077064("LBL_STAFFROLL_SNDOUT_BEGIN2");
            r->m4C = *fn_80077064("LBL_STAFFROLL_SNDOUT_TIME2");
            r->m50 = *fn_80077064("LBL_STAFFROLL_SNDNEXT2");
        }
        r->m3A = 0;
        r->m64 = *(f32*)fn_80077064("LBL_STAFFROLL_SCROLLSPEED");
        r->m60 = *fn_80077064("LBL_STAFFROLL_SCROLLWAIT_BEGIN");
        r->m68 = *fn_80077064("LBL_STAFFROLL_SCROLLWAIT_END");
        r->m9C = fn_80077064("LBL_STAFFROLL_LYRIC");
    }
    {
        total = (s64)((f32)(r->m98 * 0x20 + 0x1C0) / r->m64);
        for (i = 0; i < r->m98; i++) {
            if (staffRollTwoLines(i)) {
                total = (s64)((f32)total + 10.0f / r->m64);
            }
        }
        r->m70 = total;
    }
}

}
