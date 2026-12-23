/* fn_8007A1CC: open the save file and start the asynchronous read (process callback).
 * `busy` is volatile: the read callback fn_80079D90 clears it. That also gives the original's
 * argument order for the read call. */
#include "game/rJ_800799AC/proc.h"

struct SaveFile {
    u8 buf[0xA000];
    int fd;              /* 0xA000 */
    volatile int result; /* 0xA004 written by the callbacks */
    int size;            /* 0xA008 */
    u8 padA00C[0xC];
    u8 opened;           /* 0xA018 */
    u8 dirOpen;          /* 0xA019 */
    volatile u8 busy;    /* 0xA01A cleared by the callbacks */
    u8 padA01B;
    u8 cmdBlock[0x14];   /* 0xA01C */
    u32 tick;            /* 0xA030 */
    void* data;          /* 0xA034 */
};

extern "C" {

extern SaveFile lbl_803CD8E0;
extern const char lbl_80362390[];

void fn_80083DC4(Proc* p, int label);
void fn_80081A90(Proc* p);
int fn_80079BE4(int fd, const char* name, void* out);
int fn_802F531C(void* block, void* data, int size, int offset, void (*cb)(int)); /* CARDReadAsync */
void fn_80079D90(int);

static inline BOOL checkError(Proc* p) {
    if (lbl_803CD8E0.result < 0) {
        fn_80083DC4(p, 0x63);
        lbl_803CD8E0.busy = 0;
        return 1;
    }
    return 0;
}

void fn_8007A1CC(Proc* p) {
    if (checkError(p)) {
        return;
    }
    lbl_803CD8E0.result = fn_80079BE4(lbl_803CD8E0.fd, lbl_80362390 + 8, lbl_803CD8E0.cmdBlock);
    switch (lbl_803CD8E0.result) {
    case -4:
        fn_80081A90(p);
        break;
    default:
        lbl_803CD8E0.dirOpen = 1;
        lbl_803CD8E0.busy = 1;
        lbl_803CD8E0.result = fn_802F531C(lbl_803CD8E0.cmdBlock, lbl_803CD8E0.data, 0x26000, 0, fn_80079D90);
        if (lbl_803CD8E0.result < 0) {
            fn_80083DC4(p, 0x63);
            lbl_803CD8E0.busy = 0;
        }
        break;
    }
}
}
