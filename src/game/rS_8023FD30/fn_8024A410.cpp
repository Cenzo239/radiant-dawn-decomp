/* fn_8024A410: save job. Marks the current save data as copied (byte 0x31 set, byte 0x32 = the slot it
   came from), bumps its use count, serialises the system block and the data block into their buffers,
   seals both with a CRC-32 and writes them to the save file: the system block at 0, the data block in
   the second set of slots. The argument points at the signed slot number. Retries while the file
   system reports busy (-3). Same shape as fn_80248154 and fn_80248CCC (same source file).

   What decides the registers is the writer's constructor: the base part clears every field before the
   derived part sets the vtable and clears `own` again. The dead stores go away, but the zero is then
   born before the vtable address, which gives it (and the check result it shares a register with) one
   of the first saved registers. */
#include "game/rS_8023FD30/types.h"

struct SaveHeader {
    u64 magic;
    u32 date;
    u8 pad0C[0xC];
    u32 crc;
};

struct SaveData {
    u8 pad00[0x10];
    s64 time;
    u8 pad18[4];
    s32 count;      /* 0x1c */
    u8 pad20[0x10];
    u8 slot;        /* 0x30 */
    u8 copied;      /* 0x31 */
    u8 fromSlot;    /* 0x32 */
    u8 pad33[0xD];
    u32 flags;      /* 0x40 */
    u8 pad44[0x2C];
    u8 v70[0x1000];
};

extern "C" {
extern SaveData lbl_80429400;
extern u8 lbl_80427820[];
extern u8* lbl_804CBFD0;
extern s32 lbl_804CBFCC;
extern const char* lbl_804CAAB0;
extern const char* lbl_804CAAB8;
extern char lbl_80372B4C[];
extern char lbl_80380928[];
extern char lbl_80380940[];
s32 fn_80315C6C(void*);
s32 fn_80315A5C(void*);
int fn_80290D04(char*, u32, const char*, ...);
s32 fn_8031490C(char*, void*, s32, void*, u32);
s32 fn_80313E54(void*, s32, s32);
s32 fn_80313D74(void*, void*, u32);
s32 fn_80314C40(void*);
void* fn_80079958(u32, u32);
void fn_80079978(void*);
void fn_80078E24(void*);
void fn_8017F44C(void*, s32, u32);
void fn_80245888(void*, void*);
void fn_8024BD18(void*);
void fn_80246ADC(void*);
}

/* Memory stream: lbl_80380940 is the base vtable, lbl_80380928 the writer's. */
struct Stream {
    void* data;
    void* cur;
    u32 size;
    u8 own;
    u8 pad0D[3];
    void* vt;
    Stream() {
        data = cur = 0;
        size = 0;
        own = 0;
    }
    void close() {
        vt = lbl_80380940;
        if (own) {
            fn_80078E24(data);
            data = 0;
            own = 0;
        }
    }
};
struct StreamWriter : Stream {
    StreamWriter(void* p, u32 n) {
        vt = lbl_80380928;
        own = 0;
        data = p;
        cur = p;
        size = n;
    }
};

static inline BOOL magicOk(SaveHeader* h, u64 m, u32 d) {
    BOOL ok = 0;
    if (h->magic == m && h->date == d) {
        ok = 1;
    }
    return ok;
}
static inline BOOL headerOk(SaveHeader* h) { return magicOk(h, 0x4645313041444154ULL, 0x20060920); }
static inline BOOL sysOk(SaveHeader* h) { return magicOk(h, 0x4645313041535953ULL, 0x20061002); }

static inline u32 crcCalc(u32* t, u8* p, int n) {
    u32 c = 0xFFFFFFFF;
    for (int i = 0; i < n; i++) {
        c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    }
    return c ^ 0xFFFFFFFF;
}
static inline u32* crcTableNew() {
    u32* t = (u32*)fn_80079958(0x400, 0x40);
    for (u32 i = 0; i < 0x100; i++) {
        u32 c = i;
        for (int j = 0; j < 8; j++) {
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
static inline void crcSeal(SaveHeader* h, int size) {
    u32* t = crcTableNew();
    h->crc = 0;
    h->crc = crcCalc(t, (u8*)h, size);
    fn_80079978(t);
}

static inline s32 slotPos(s8* slot) { return *slot * 0x18000 + 0x94000; }

#pragma use_lmw_stmw on
extern "C" int fn_8024A410(s8* arg) {
    u8* data;
    SaveHeader* buf;
    SaveHeader* buf2;
    SaveData* sys;
    void* work;
    s32 err;
    u8 slot;
    fn_80246ADC(arg);
    sys = &lbl_80429400;
    data = lbl_80427820;
    sys->copied = 1;
    slot = sys->fromSlot = sys->slot;
    sys->count++;
    data[0x1BC9] = slot;
    buf = (SaveHeader*)fn_80079958(0x4000, 0x40);
    buf2 = (SaveHeader*)lbl_804CBFD0;
    work = fn_80079958(0x2000, 0x40);
    fn_8017F44C(buf, -1, 0x4000);
    fn_8017F44C(buf2, -1, 0x18000);
    {
        StreamWriter w(buf, 0x4000);
        fn_80245888(data, &w);
        if (sysOk(buf)) {
            crcSeal(buf, 0x4000);
        }
        w.close();
    }
    {
        StreamWriter w(buf2, 0x18000);
        fn_8024BD18(&w);
        if (headerOk(buf2)) {
            crcSeal(buf2, 0x18000);
        }
        w.close();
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
        err = fn_80313E54(info, slotPos(arg), 0);
        if (err != slotPos(arg)) {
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
#pragma use_lmw_stmw off
