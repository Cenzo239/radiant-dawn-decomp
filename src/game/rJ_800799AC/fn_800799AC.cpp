/* CRC32 and the reader of the GameCube memory card save (mcard.h), with its two processes and its strings. */
#include "game/rJ_800799AC/mcard.h"

#pragma pool_strings on
#pragma readonly_strings on /* the names of the processes and the string pool are .rodata */

extern "C" {

void fn_80083DC4(Proc* p, int label);
Proc* fn_80081050(void* script, Proc* parent);
Proc* fn_80081194(void* script, Proc* parent);
void fn_80081A90(Proc* p);
int fn_802F55B0(int fd, int index, char* name);
int fn_80291188(const char* a, const char* b);
int fn_8028E6E0(const char* a, const char* b, int n);
int fn_802F4E04(int fd, int index, void* out);
int fn_802F1C8C(int fd);
int fn_802F4318(int a, int b, int* out);
int fn_802F4A64(int fd, void* buf, void (*a)(int), void (*b)(int));
int fn_802F4224(int fd, void (*cb)(int));
int fn_802F531C(void* block, void* data, int size, int x, void (*cb)(int));
int fn_802F4FE8(void* block);
int fn_802F4C08(int fd);
u32 OSGetTick(void);

/* Build the CRC32 table */
void fn_800799AC(u32* table) {
    int i;
    int j;
    u32 c;
    for (i = 0; i < 0x100; i++) {
        c = i;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c >>= 1;
            }
        }
        *table++ = c;
    }
}

/* CRC32 */
u32 fn_80079A6C(u32* table, const u8* data, int len) {
    u32 c = 0xFFFFFFFF;
    int i;
    for (i = 0; i < len; i++) {
        c = (c >> 8) ^ table[(c ^ data[i]) & 0xFF];
    }
    return c ^ 0xFFFFFFFF;
}

#pragma use_lmw_stmw on
/* Find a directory entry and open it */
int fn_80079BE4(int fd, const char* name, void* out) {
    struct {
        char name[0x28];
        char kind[4];
        char ext[2];
        u8 pad[0x70 - 0x2E];
    } e;
    int found = -1;
    int i;
    int r;
    for (i = 0; i < 0x7F && found < 0; i++) {
        r = fn_802F55B0(fd, i, e.name);
        switch (r) {
        case -4:
        case -10:
            break;
        case 0:
            if (fn_80291188(e.name, name) == 0 &&
                fn_8028E6E0(e.kind, "GFEE", 4) == 0 && /* game code and maker code, US version */
                fn_8028E6E0(e.ext, "01", 2) == 0) {
                found = i;
            }
            break;
        default:
            return r;
        }
    }
    if (found >= 0) {
        return fn_802F4E04(fd, found, out);
    }
    return -4;
}
#pragma use_lmw_stmw off

/* The pool has strings between those of fn_80079BE4 and fn_80079E84 that no function of the DOL uses: their functions
 * were never called, so the linker dropped them. These two hold the strings in the original order; the first one is
 * only a list, its real body is not known. (Declared first: the TU generator drops a helper that nothing names.) */
static void cardImageStrings(const char** p);
static const char* cardResultName(int result);
#pragma push
#pragma force_active off
static void cardImageStrings(const char** p) {
    p[0] = "FIREEMBLEM8J"; /* the file fn_8007A1CC reads */
    p[1] = "C:\\FE8.mci";  /* a memory card image on a development PC */
    p[2] = "GFEJ01";       /* game and maker code, Japanese version */
    p[3] = "";
    p[4] = "GFEE01";       /* US version */
}

/* Name of a CARD result, for debug output (Shift-JIS) */
static const char* cardResultName(int result) {
    switch (result) {
    case 1: return "UNLOCKED";
    case 0: return "READY...\x90\xB3\x8F\xED"; /* "normal" */
    case -1: return "BUSY...\x8F\x88\x97\x9D\x92\x86"; /* "working" */
    case -2: return "WRONGDEVICE...\x88\xD9\x8F\xED\x82\xC8\x83\x66\x83\x6F\x83\x43\x83\x58"; /* "abnormal device" */
    case -3: /* "there is no card" */
        return "NOCARD...\x83\x4A\x81\x5B\x83\x68\x82\xAA\x91\xB6\x8D\xDD\x82\xB5\x82\xC8\x82\xA2";
    case -4: /* "there is no file" */
        return "NOFILE...\x83\x74\x83\x40\x83\x43\x83\x8B\x82\xAA\x91\xB6\x8D\xDD\x82\xB5\x82\xC8\x82\xA2";
    case -5: return "IOERROR...\x93\xFC\x8F\x6F\x97\xCD\x83\x47\x83\x89\x81\x5B"; /* "input/output error" */
    case -6: /* "broken memory card" */
        return "BROKEN...\x89\xF3\x82\xEA\x82\xBD\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68";
    case -7: return "EXIST...\x91\xB6\x8D\xDD\x82\xB7\x82\xE9"; /* "exists" */
    case -8: /* "not enough free entries" */
        return "NOENT...\x8B\xF3\x82\xAB\x83\x47\x83\x93\x83\x67\x83\x8A\x82\xCC\x95\x73\x91\xAB";
    case -9: return "INSSPACE...";
    case -10: return "NOPERM...";
    case -11: return "LIMIT...\x8C\xC0\x8A\x45"; /* "limit" */
    case -12: /* "the name is too long" */
        return "NAMETOOLONG...\x96\xBC\x91\x4F\x82\xAA\x92\xB7\x82\xB7\x82\xAC\x82\xE9";
    case -13: /* "memory card formatted abroad" */
        return "ENCODING...\x8A\x43\x8A\x4F\x83\x74\x83\x48\x81\x5B\x83\x7D\x83\x62\x83\x67\x8D\xCF\x82\xDD"
               "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68";
    case -14: return "CANCELED...\x83\x4C\x83\x83\x83\x93\x83\x5A\x83\x8B\x82\xB3\x82\xEA\x82\xBD"; /* "canceled" */
    case -128: return "FATAL_ERROR...\x92\x76\x96\xBD\x93\x49\x82\xC8\x83\x47\x83\x89\x81\x5B"; /* "fatal error" */
    }
    return 0;
}
#pragma pop

#if !TARGET_PC /* the port takes the data objects from the dtk split */
SaveFile lbl_803CD8E0 __attribute__((aligned(32))); /* the CARD library wants its work area 32-byte aligned */
#endif

int fn_80079D60(void) {
    int t = 1;
    if (lbl_803CD8E0.result != -1 && lbl_803CD8E0.busy == 0) {
        t = 0;
    }
    return t;
}

void fn_80079D90(int);

void fn_80079DD8(int) {
    lbl_803CD8E0.opened = 0;
    lbl_803CD8E0.dirOpen = 0;
    lbl_803CD8E0.busy = 0;
    lbl_803CD8E0.result = -3;
}

int fn_80079E00(Proc* p) {
    if (lbl_803CD8E0.result < 0) {
        fn_80083DC4(p, 0x63);
        lbl_803CD8E0.busy = 0;
        return 1;
    }
    return 0;
}

int fn_80079E5C(void) {
    return lbl_803CD8E0.result;
}

void fn_80079E70(int r) {
    lbl_803CD8E0.result = r;
}

/* 0 if the save starts with this mark: fn_801062C0 then reports that there is no file (-4) */
int fn_80079E84(const char* s) {
    return fn_80291188(s, "WORKING") != 0;
}

static inline BOOL isDone(void) {
    int t = 1;
    if (lbl_803CD8E0.result != -1 && lbl_803CD8E0.busy == 0) {
        t = 0;
    }
    return t;
}

static inline BOOL isOk(void) {
    int t = 0;
    if (lbl_803CD8E0.result == 0 && lbl_803CD8E0.busy == 0) {
        t = 1;
    }
    return t;
}


int fn_80079EBC(Proc* p) {
    lbl_803CD8E0.fd = 0;
    lbl_803CD8E0.opened = 0;
    lbl_803CD8E0.dirOpen = 0;
    lbl_803CD8E0.busy = 0;
    lbl_803CD8E0.result = fn_802F4318(lbl_803CD8E0.fd, 0, &lbl_803CD8E0.size);
    if (isDone()) {
        return 1;
    }
    if (!isOk()) {
        fn_80083DC4(p, 0x63);
        return 1;
    }
    return isDone();
}

void fn_80079FC8(Proc* p) {
    if (!isOk()) {
        fn_80083DC4(p, 0x63);
        return;
    }
    if (lbl_803CD8E0.size != 0x2000) {
        lbl_803CD8E0.result = -0x41;
        fn_80083DC4(p, 0x63);
        return;
    }
    lbl_803CD8E0.busy = 1;
    lbl_803CD8E0.result = fn_802F4A64(lbl_803CD8E0.fd, lbl_803CD8E0.buf, fn_80079DD8, fn_80079D90);
}

void fn_8007A084(Proc* p) {
    switch (lbl_803CD8E0.result) {
    case 0:
    case -6:
        lbl_803CD8E0.busy = 1;
        lbl_803CD8E0.result = fn_802F4224(lbl_803CD8E0.fd, fn_80079D90);
        if (lbl_803CD8E0.result < 0) {
            fn_80083DC4(p, 0x50);
        }
        break;
    }
}

void fn_8007A120(void) {
    switch (lbl_803CD8E0.result) {
    case 0:
        lbl_803CD8E0.opened = 1;
        break;
    case -6:
    case -13:
        lbl_803CD8E0.opened = 1;
        break;
    }
}

void fn_8007A174(void) {
    lbl_803CD8E0.tick = OSGetTick();
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803808A0[];
extern u8 lbl_803808F0[];
#else
Proc* fn_8007A1A4(Proc* parent);
void fn_8007A1CC(Proc* p);
void fn_8007A2E0(Proc* p);
#pragma pool_strings off /* the names are objects of their own, before the pool of the functions */
/* Process that mounts the memory card in slot A. Script commands: 0x200F calls a function once, 0x2014 calls it every
 * frame until it returns 0, 0xNNNN1001 is a label. */
void* lbl_803808A0[20] = {
    (void*)0x2003, (void*)"E_MCMount",
    (void*)0x54911001,                 /* label 0x5491, not used */
    (void*)0x200F, (void*)fn_8007A174, /* note the time */
    (void*)0x2014, (void*)fn_80079EBC, /* probe the slot */
    (void*)0x200F, (void*)fn_80079FC8, /* mount the card */
    (void*)0x2014, (void*)fn_80079D60, /* wait for the callback */
    (void*)0x200F, (void*)fn_8007A084, /* check the file system */
    (void*)0x2014, (void*)fn_80079D60,
    (void*)0x00501001,                 /* label 0x50: the check did not start */
    (void*)0x200F, (void*)fn_8007A120, /* note that the card is mounted */
    (void*)0x00631001,                 /* label 0x63: error */
    0,
};
/* Process that reads the save to the buffer given to fn_8007A3BC */
void* lbl_803808F0[14] = {
    (void*)0x2003, (void*)"E_MCRead",
    (void*)0x200F, (void*)fn_8007A1A4, /* start E_MCMount, which blocks this process until it ends */
    (void*)0x100A,                     /* go on in the next frame */
    (void*)0x200F, (void*)fn_8007A1CC, /* open the file and start to read it */
    (void*)0x2014, (void*)fn_80079D60, /* wait for the callback */
    (void*)0x200F, (void*)fn_8007A2E0, /* close the file, unmount the card */
    (void*)0x00631001,                 /* label 0x63: error */
    0,
};
#pragma pool_strings on
#endif

Proc* fn_8007A1A4(Proc* parent) {
    if (parent == 0) {
        return fn_80081050(lbl_803808A0, (Proc*)2);
    }
    return fn_80081194(lbl_803808A0, parent);
}

static inline BOOL checkError(Proc* p) {
    if (lbl_803CD8E0.result < 0) {
        fn_80083DC4(p, 0x63);
        lbl_803CD8E0.busy = 0;
        return 1;
    }
    return 0;
}

void fn_8007A2E0(Proc* p) {
    if (checkError(p)) {
        return;
    }
    if (lbl_803CD8E0.dirOpen != 0) {
        fn_802F4FE8(lbl_803CD8E0.cmdBlock);
        lbl_803CD8E0.dirOpen = 0;
    }
    if (lbl_803CD8E0.opened != 0) {
        if (lbl_803CD8E0.opened != 0) {
            fn_802F4C08(lbl_803CD8E0.fd);
            lbl_803CD8E0.opened = 0;
        }
    }
    lbl_803CD8E0.tick = OSGetTick() - lbl_803CD8E0.tick;
}

Proc* fn_8007A3BC(void* data, Proc* parent) {
    lbl_803CD8E0.data = data;
    return fn_80081194(lbl_803808F0, parent);
}


/* Memory stream: a buffer (owned or not) and a position in it. Used all over the game; its class tables and its inline
 * virtual functions ended up in this file. */
struct BlockVt;
struct Block {
    void* p;     /* 0x00 the buffer */
    void* end;   /* 0x04 current position */
    void* v8;    /* 0x08 size */
    u8 owns;     /* 0x0C the destructor frees the buffer */
    u8 pad[3];
    BlockVt* vt; /* 0x10 */
};

/* Class table of a stream */
struct BlockVt {
    void* rtti;                  /* 0x00 no RTTI */
    int offset;                  /* 0x04 */
    void* (*buffer)(Block*);     /* 0x08 */
    int (*length)(Block*);       /* 0x0C */
    void* (*position)(Block*);   /* 0x10 */
    Block* (*dtor)(Block*, int); /* 0x14 */
};
extern BlockVt lbl_80380940;
void fn_80078E24(void* p);
void fn_80079210(void* p);

static inline void blockDtor(Block* b) {
    if (b != 0) {
        b->vt = &lbl_80380940;
        if (b->owns != 0) {
            fn_80078E24(b->p);
            b->p = 0;
            b->owns = 0;
        }
    }
}

Block* fn_80079CE0(Block* b, int del) {
    if (b != 0) {
        blockDtor(b);
        if (del > 0) {
            fn_80079210(b);
        }
    }
    return b;
}

/* The last string of the pool has no user either: a texture, the memory card icon by its name */
static const char* cardIconName(void);
#pragma push
#pragma force_active off
static const char* cardIconName(void) {
    return "window/cardicon.tpl";
}
#pragma pop

Block* fn_8007A3D8(Block* b, int del);
void* fn_8007A454(Block* b);
Block* fn_8007A45C(Block* b, int del);
void* fn_8007A4DC(Block* b);
int fn_8007A4E4(Block* b);
void* fn_8007A4F4(Block* b);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The two stream classes, weak because all their functions are inline: other units name them too. */
__declspec(weak) BlockVt lbl_80380928 = { /* for writing: the length is what has been written */
    0, 0, fn_8007A454, fn_8007A4E4, fn_8007A4DC, fn_8007A45C,
};
__declspec(weak) BlockVt lbl_80380940 = { /* base class, for reading: the length is the size */
    0, 0, fn_8007A454, (int (*)(Block*))fn_8007A4F4, fn_8007A4DC, fn_8007A3D8,
};
#endif

Block* fn_8007A3D8(Block* b, int del) {
    if (b != 0) {
        b->vt = &lbl_80380940;
        if (b->owns != 0) {
            fn_80078E24(b->p);
            b->p = 0;
            b->owns = 0;
        }
        if (del > 0) {
            fn_80079210(b);
        }
    }
    return b;
}

void* fn_8007A454(Block* b) {
    return b->p;
}

Block* fn_8007A45C(Block* b, int del) {
    if (b != 0) {
        blockDtor(b);
        if (del > 0) {
            fn_80079210(b);
        }
    }
    return b;
}

void* fn_8007A4DC(Block* b) {
    return b->end;
}

int fn_8007A4E4(Block* b) {
    return (int)b->end - (int)b->p;
}

void* fn_8007A4F4(Block* b) {
    return b->v8;
}

}
