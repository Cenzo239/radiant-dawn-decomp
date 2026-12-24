/* fn_80246ADC: save job. Reads banner.bin back and compares its CRC-32 with the one the system block
   keeps (+0x1BCC). The result goes to lbl_804CBFCC: 0 = good, -0xC = no valid system block in memory,
   -0x100 = wrong CRC, else the file system's error. Retries while that reports busy (-3).
   Matched with decompdecomp agents; plain C since the file is merged into its link unit. */
#include "game/rS_8023FD30/types.h"

extern s32 lbl_804CBFCC;
extern const char* lbl_804CAAB0;
extern const char* lbl_804CAAB4;
extern char lbl_80372B4C[];
extern u8 lbl_80427820[];
s32 fn_80315C6C(void*);
s32 fn_80315A5C(void*);
int fn_80290D04(char*, u32, const char*, ...);
void* fn_80079958(u32, u32);
void fn_80079978(void*);
int fn_80314598(char*, void*, int);
int fn_80313C94(void*, void*, int);
int fn_80314818(void*);

static inline u32 crcCalc(u32* t, u8* p, int n) {
    u32 c = 0xFFFFFFFF;
    int i;
    for (i = 0; i < n; i++) {
        c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    }
    return c ^ 0xFFFFFFFF;
}
#pragma use_lmw_stmw on

int fn_80246ADC(void) {
    u8* banner = (u8*)fn_80079958(0xF0A0, 0x40);
    u32* table = (u32*)fn_80079958(0x400, 0x40);
    int err;
    u32 info[0x24];
    char home[0x40];
    char path[0x40];

    do {
        u32 i;
        u32* entry;
        int valid;

        err = fn_80315C6C(home);
        if (err != 0) goto done;
        err = fn_80315A5C(home);
        if (err != 0) goto done;
        fn_80290D04(path, sizeof(path), lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB4);
        err = fn_80314598(path, info, 1);
        if (err != 0) goto done;
        err = fn_80313C94(info, banner, 0xF0A0);
        if (err != 0xF0A0) {
            if (err == 0) err = -8;
            fn_80314818(info);
            goto done;
        }
        err = fn_80314818(info);
        if (err != 0) goto done;
        valid = 0;
        if (*(u64*)lbl_80427820 == 0x4645313041535953ULL &&
            *(u32*)(lbl_80427820 + 8) == 0x20061002) {
            valid = 1;
        }
        if (!valid) {
            err = -0xC;
            goto done;
        }
        entry = table;
        for (i = 0; i < 0x100; i++) {
            u32 value = i;
            int bit;
            for (bit = 0; bit < 8; bit++) {
                if (value & 1) {
                    value = (value >> 1) ^ 0xEDB88320;
                } else {
                    value >>= 1;
                }
            }
            *entry++ = value;
        }
        if (*(u32*)(lbl_80427820 + 0x1BCC) != crcCalc(table, banner, 0xF0A0)) {
            err = -0x100;
        }
    done:
        lbl_804CBFCC = err;
    } while (err == -3);
    fn_80079978(banner);
    fn_80079978(table);
    return 0;
}
