#include "game/rS_8023FD30/savejob.h"
/* fn_80246E68: save job that writes a fresh system block, the banner (fn_802465E0) and the slots (fn_80247D88). Exact.
   Proposed name: SaveJob_CreateSystemFile.
   Lever: the date is stored through its own address, and KeepInUse() names that address once more in a branch that
   never runs. It has no effect at run time and leaves no instruction: a device, probably not in the original.
   With `s->date = SYS_DATE;` and `fn_80079978(work);` instead, 7 of 452 words differ, all in the entry block.
   Check with: check_func.py --symbol-map fn_80246E68.symbols.json --strict-references. */
extern "C" {
void fn_801E74CC(void);
u8 fn_80244D88(void);
void fn_8017F44C(void*, s32, u32);
s64 OSGetTime(void);
void* fn_80079958(u32, u32);
void fn_80079978(void*);
void fn_80078E24(void*);
s32 fn_80315C6C(void*);
s32 fn_80315A5C(void*);
int fn_80290D04(char*, u32, const char*, ...);
s32 fn_80313B24(char*);
s32 fn_80313A38(char*, s32, s32);
s32 fn_8031490C(char*, void*, s32, void*, u32);
s32 fn_80313D74(void*, void*, u32);
s32 fn_80314C40(void*);
void fn_802465E0(void*);
void fn_80247D88(void*);
extern s32 lbl_804CBFCC;
extern const char* lbl_804CAAB0;
extern const char* lbl_804CAAB8;
extern char lbl_80372B4C[];
extern char lbl_80380928[];
extern char lbl_80380940[];
}
#define SYS_MAGIC 0x4645313041535953ULL   /* "FE10ASYS" */
#define SYS_DATE 0x20061002
#define SYS_REVISION 7
struct SaveHeader {            /* start of a serialised block */
    u64 magic;
    u32 date;
    u8 pad0C[0xC];
    u32 crc;
    BOOL IsSystem() const {
        BOOL ok = 0;
        if (magic == SYS_MAGIC && date == SYS_DATE) {
            ok = 1;
        }
        return ok;
    }
};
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
    void Close() {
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
static inline u32 Crc32(u32* t, u8* p, int n) {
    u32 c = 0xFFFFFFFF;
    for (int i = 0; i < n; i++) {
        c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    }
    return c ^ 0xFFFFFFFF;
}
static inline u32* NewCrcTable() {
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
static inline void Seal(SaveHeader* h, int size) {
    u32* t = NewCrcTable();
    h->crc = 0;
    h->crc = Crc32(t, (u8*)h, size);
    fn_80079978(t);
}
extern "C" void fn_80245888(SysData*, Stream*);   /* SysData::Write */

/* Always NEVER. With an int, bool or const local instead, the plain entry block comes back. */
enum Never { NEVER, TAKEN };

/* Returns p; the branch never runs. */
static inline void* KeepInUse(void* p, void* other) {
    Never never = NEVER;
    if (never) {
        p = other;
    }
    return p;
}

/* A fresh system block: the reset of SysData::Clear() with the real header, stamped with the time.
   `date` is &s->date (see the header). */
static inline void SetupSysData(SysData* s, u32* date) {
    s->magic = SYS_MAGIC;
    *date = SYS_DATE;
    s->revision = SYS_REVISION;
    s->created = 0;
    s->x1C.Clear();
    s->x28.Clear();
    s->flags.Clear();
    s->x189C.Clear();
    s->extra.ClearMirrored();
    fn_801E74CC();
    ForEach(s->records, s->records + 30, ClearRecordFn(&ClearRecord::Clear));
    s->x1BC8 = fn_80244D88();
    s->lastSlot = -1;
    s->created = OSGetTime();
}

extern "C" {
#pragma push
#pragma use_lmw_stmw on
int fn_80246E68(void* arg) {
    SysData* sys = &sSysData;
    u32* date = &sys->date;
    SetupSysData(sys, date);
    SaveHeader* buf = (SaveHeader*)fn_80079958(0x124000, 0x40);
    void* work = fn_80079958(0x2000, 0x40);
    fn_8017F44C(buf, -1, 0x124000);
    StreamWriter w(buf, 0x4000);
    fn_80245888(sys, &w);
    if (buf->IsSystem()) {
        Seal(buf, 0x4000);
    }
    s32 err;
    do {
        u32 info[0x24];
        char tmp[0x40];
        char name[0x40];
        err = fn_80315C6C(tmp);
        if (err != 0) goto done;
        err = fn_80315A5C(tmp);
        if (err != 0) goto done;
        fn_80290D04(name, 0x40, lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB8);
        err = fn_80313B24(name);
        if (err != 0 && err != -0xC) goto done;
        err = fn_80313A38(name, 0x3C, 0);
        if (err != 0) goto done;
        err = fn_8031490C(name, info, 2, work, 0x2000);
        if (err != 0) goto done;
        err = fn_80313D74(info, buf, 0x124000);
        if (err != 0x124000) {
            if (err == 0) {
                err = -8;
            }
            fn_80314C40(info);
            goto done;
        }
        err = fn_80314C40(info);
        if (err != 0) goto done;
        fn_802465E0(arg);
        err = lbl_804CBFCC;
        if (err != 0) goto done;
        fn_80247D88(arg);
        err = lbl_804CBFCC;
    done:
        lbl_804CBFCC = err;
    } while (err == -3);
    fn_80079978(buf);
    fn_80079978(KeepInUse(work, date));
    w.Close();
    return 0;
}
#pragma pop
}
