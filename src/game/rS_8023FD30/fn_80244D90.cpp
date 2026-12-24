#include "game/rS_8023FD30/savejob.h"
/* The reset of the system block (SysData::Clear) and the two save jobs that start with it. */
extern "C" {
extern void* lbl_804CBFD0;
extern s32 lbl_804CBFCC;
extern const char* lbl_804CAAB0;
extern const char* lbl_804CAAB4;
extern const char* lbl_804CAAB8;
extern char lbl_80372B4C[];
extern char lbl_80372950[];
void* fn_80079940(u32, u32);
void fn_8017F44C(void*, s32, u32);
s32 fn_80315C6C(void*);
s32 fn_80315A5C(void*);
int fn_80290D04(char*, u32, const char*, ...);
s32 fn_80313B24(char*);
void fn_801E74CC(void);
u8 fn_80244D88(void);
s32 fn_80246460(void);
}

/* SysData::Clear() as the two functions below inline it: fn_80244D90 with the stack slots of its
   temporaries mirrored (see SysExtra::ClearMirrored). */
static inline void ClearSysData(SysData* s) {
    s->ClearStart();
    s->extra.ClearMirrored();
    fn_801E74CC();
    ForEach(s->records, s->records + 30, ClearRecordFn(&ClearRecord::Clear));
    s->x1BC8 = fn_80244D88();
    s->lastSlot = -1;
}
/* SlotHeader::Clear(); its out-of-line copy is fn_80245DC4 */
static inline void ClearSlotHeader(SlotHeader* s) {
    s->ClearStart();
    fn_8017F44C(s->transfer, -1, 0x1000);
}

extern "C" {
/* SysData::Clear() */
void fn_80244D90(SysData* s) {
    s->ClearStart();
    s->extra.Clear();
    fn_801E74CC();
    ForEach(s->records, s->records + 30, ClearRecordFn(&ClearRecord::Clear));
    s->x1BC8 = fn_80244D88();
    s->lastSlot = -1;
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Proc script: ends when the save worker has finished. */
const void* lbl_803910F0[7] = {
    (void*)0x2003, lbl_80372950 /* "E_JoinSaveDataThread" */, (void*)0x1008, (void*)0x100A,
    (void*)0x2015, (void*)fn_80246460, 0,
};
#endif

/* Resets both blocks and allocates the slot buffer. */
void fn_80246100(void) {
    ClearSysData(&sSysData);
    ClearSlotHeader(&sSlotHeader);
    lbl_804CBFD0 = fn_80079940(0x18000, 0x40);
    lbl_804CBFCC = 0;
}

#if !TARGET_PC
/* The constant behind the functor of fn_80246E68, which has no exact C yet: the compiler makes one
   such constant per function that resets the block. Delete this when that function links from C. */
void (ClearRecord::*lbl_80391134)() = &ClearRecord::Clear;
#endif

/* Save job: resets both blocks and deletes the save file and its banner. */
int fn_80247578(void) {
    SysData* sys = &sSysData;
    SlotHeader* slot = &sSlotHeader;
    ClearSysData(sys);
    ClearSlotHeader(slot);
    s32 err;
    do {
        char tmp[0x40];
        char name[0x40];
        err = fn_80315C6C(tmp);
        if (err != 0) goto done;
        err = fn_80315A5C(tmp);
        if (err != 0) goto done;
        fn_80290D04(name, 0x40, lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB8);
        err = fn_80313B24(name);
        if (err == 0 || err == -0xC) {
            do {
                char name2[0x40];
                char tmp2[0x40];
                err = fn_80315C6C(tmp2);
                if (err != 0) goto done2;
                err = fn_80315A5C(tmp2);
                if (err != 0) goto done2;
                fn_80290D04(name2, 0x40, lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB4);
                err = fn_80313B24(name2);
            done2:
                lbl_804CBFCC = err;
            } while (err == -3);
        }
    done:
        lbl_804CBFCC = err;
    } while (err == -3);
    return 0;
}
}
