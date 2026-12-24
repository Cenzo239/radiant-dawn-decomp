/* fn_80248CCC: save job. Writes the save data in memory to the slot the argument points at: stamps the slot number
   (the data is no longer a suspended game), bumps the use count, serialises the system block and the slot into
   their buffers, seals both with a CRC-32 and writes them, the system block at 0 and the slot in the first set of
   slots. Retries while the file system reports busy (-3). Same shape as fn_80248154 and fn_8024A410 (same source
   file). Matched with decompdecomp agents; plain C since the file is merged into its link unit. */
#include "game/rS_8023FD30/types.h"

typedef struct SaveHeader {
    u64 magic;
    u32 date;
    u8 pad0C[0xC];
    u32 crc;
} SaveHeader;

/* Memory stream: lbl_80380940 is the base vtable, lbl_80380928 the writer's. */
typedef struct Reader {
    void* data;
    void* cur;
    u32 size;
    u8 own;
    u8 pad0D[3];
    void* vt;
} Reader;

typedef struct SysHeader {
    u8 pad00[0x10];
    s64 time;
    u8 pad18[4];
    s32 count;
    u8 pad20[0x10];
    u8 slot;        /* +0x30 */
    u8 suspended;
    u8 pad32[0xE];
    u32 flags;
    u8 pad44[0x2C];
    u8 v70[0x1000];
} SysHeader;

extern u8* lbl_804CBFD0;
extern s32 lbl_804CBFCC;
extern const char* lbl_804CAAB0;
extern const char* lbl_804CAAB8;
extern char lbl_80372B4C[];
extern char lbl_80380928[];
extern char lbl_80380940[];
extern u8 lbl_80427820[];
extern SysHeader lbl_80429400;
s32 fn_80315C6C(void*);
s32 fn_80315A5C(void*);
int fn_80290D04(char*, u32, const char*, ...);
s32 fn_80313E54(void*, s32, s32);
s32 fn_8031490C(char*, void*, s32, void*, u32);
s32 fn_80313D74(void*, void*, u32);
s32 fn_80314C40(void*);
void* fn_80079958(u32, u32);
void fn_80079978(void*);
void fn_80078E24(void*);
void fn_8017F44C(void*, s32, u32);
void fn_80245888(void*, void*);
void fn_8024BD18(void*);
int fn_80246ADC(void);

static inline u32 crcCalc(u32* t, u8* p, int n) {
    u32 c = 0xFFFFFFFF;
    int i;
    for (i = 0; i < n; i++) {
        c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    }
    return c ^ 0xFFFFFFFF;
}
static inline u32* crcTableNew(void) {
    u32* t = (u32*)fn_80079958(0x400, 0x40);
    u32 i;
    for (i = 0; i < 0x100; i++) {
        u32 c = i;
        int j;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c = c >> 1;
            }
        }
        t[i] = c;
    }
    return t;
}

#pragma use_lmw_stmw on
int fn_80248CCC(s8* arg) {
    BOOL ok;
    u8* data;
    SaveHeader* buf;
    SaveHeader* buf2;
    SysHeader* sys;
    void* work;
    s32 err;
    u8 slot;
    fn_80246ADC();
    sys = &lbl_80429400;
    data = lbl_80427820;
    ok = 0;
    sys->suspended = ok;
    slot = sys->slot = *(u8*)arg;
    sys->count++;
    data[0x1BC9] = slot;
    buf = (SaveHeader*)fn_80079958(0x4000, 0x40);
    buf2 = (SaveHeader*)lbl_804CBFD0;
    work = fn_80079958(0x2000, 0x40);
    fn_8017F44C(buf, -1, 0x4000);
    fn_8017F44C(buf2, -1, 0x18000);
    {
        Reader w;
        w.vt = lbl_80380928;
        w.own = ok;
        w.data = buf;
        w.cur = buf;
        w.size = 0x4000;
        fn_80245888(data, &w);
        ok = 0;
        if (buf->magic == 0x4645313041535953ULL && buf->date == 0x20061002) {
            ok = 1;
        }
        if (ok) {
            u32* t = crcTableNew();
            buf->crc = 0;
            buf->crc = crcCalc(t, (u8*)buf, 0x4000);
            fn_80079978(t);
        }
        w.vt = lbl_80380940;
        if (w.own) {
            fn_80078E24(w.data);
            w.data = 0;
            w.own = 0;
        }
    }
    {
        Reader w;
        ok = 0;
        w.vt = lbl_80380928;
        w.own = ok;
        w.data = buf2;
        w.cur = buf2;
        w.size = 0x18000;
        fn_8024BD18(&w);
        if (buf2->magic == 0x4645313041444154ULL && buf2->date == 0x20060920) {
            ok = 1;
        }
        if (ok) {
            u32* t = crcTableNew();
            buf2->crc = 0;
            buf2->crc = crcCalc(t, (u8*)buf2, 0x18000);
            fn_80079978(t);
        }
        w.vt = lbl_80380940;
        if (w.own) {
            fn_80078E24(w.data);
            w.data = 0;
            w.own = 0;
        }
    }
    do {
        u32 info[0x24];
        char tmp[0x40];
        char name[0x40];
        err = fn_80315C6C(tmp);
        if (err != 0) goto done;
        err = fn_80315A5C(tmp);
        if (err != 0) goto done;
        fn_80290D04(name, 0x40, lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB8);
        err = fn_8031490C(name, info, 2, work, 0x2000);
        if (err != 0) goto done;
        err = fn_80313E54(info, 0, 0);
        if (err != 0) {
            if (err == 0) {
                err = -8;
            }
            fn_80314C40(info);
            goto done;
        }
        err = fn_80313D74(info, buf, 0x4000);
        if (err != 0x4000) {
            if (err == 0) {
                err = -8;
            }
            fn_80314C40(info);
            goto done;
        }
        err = fn_80313E54(info, *arg * 0x18000 + 0x4000, 0);
        if (err != *arg * 0x18000 + 0x4000) {
            if (err == 0) {
                err = -8;
            }
            fn_80314C40(info);
            goto done;
        }
        err = fn_80313D74(info, buf2, 0x18000);
        if (err != 0x18000) {
            if (err == 0) {
                err = -8;
            }
            fn_80314C40(info);
            goto done;
        }
        err = fn_80314C40(info);
    done:
        lbl_804CBFCC = err;
    } while (err == -3);
    fn_80079978(buf);
    fn_80079978(work);
    return 0;
}
