#include "game/rF_8017F400/u_801A2588.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D10C) */
extern "C" {
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
/* the rectangle that fn_801A2570 gives to GXSetScissor */
struct ClipRect {
    s16 x, y, w, h;
    ClipRect() {}
};
extern void fn_801A2570(void* p, void* arg);
extern f32 fn_8017F68C(int a, f32 x, f32 y, f32 t, f32 d);
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern void* fn_80006A0C(void*, int);
extern const u8* fn_800CD204(int);
extern void fn_801BC88C(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E174(int, int);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
extern void fn_8007E7B4(void);
extern void fn_8007E74C(void (*)(void*, void*), void*);
extern const char* fn_800D0864(const char*);
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800804D4(int, int, int, int);
extern void fn_80080308(void);
extern void fn_80070688(f32, f32, f32, f32);
extern void fn_80074EB4(int, int, int, int);
extern u32 fn_8025F6A0(const char*);    /* state of a glossary entry: 0 not known yet */
extern void** fn_802600A4(const char*); /* its record; it starts with the id of the person */
extern void* fn_80076F54(void*);
extern const char* fn_80118C44(void*);
extern int fn_801D09F0(void);
extern void fn_800712E8(int, int, int);
extern void fn_80072ACC(int, int, int, int, int, int, int);
extern void fn_801C6D9C(char*, int, int, int);
extern void fn_8017980C(void*, int, int, int);
extern void fn_80179888(void*, int);
extern void fn_8017985C(void*, int);
extern void fn_80179864(void*, int);
extern void fn_80179854(void*, f32);
extern void fn_80179A84(void*);
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
#pragma push
#pragma pool_strings off /* the strings of the tables are objects of their own, in front of the pool */

/* "DF_" (glossary entry) and the Japanese word for person: in front of every name */
#define PERSON "DF_\x90\x6C\x95\xA8"

/* The pictures in the order of the list: the person's glossary entry, by its Japanese name (Shift-JIS, given here in
   roman letters), and the file. */
PicEntry lbl_80388AA0[] = {
    { PERSON "\x83\x7E\x83\x4A\x83\x84", "micaiah" },                                 /* Mikaya */
    { PERSON "\x83\x54\x83\x55", "sothe" },                                           /* Saza */
    { PERSON "\x83\x6D\x83\x43\x83\x58", "nolan" },                                   /* Noisu */
    { PERSON "\x83\x47\x83\x66\x83\x42", "edward" },                                  /* Edi */
    { PERSON "\x83\x8C\x83\x49\x83\x69\x83\x8B\x83\x68", "leonardo" },                /* Reonarudo */
    { PERSON "\x83\x8D\x81\x5B\x83\x89", "laura" },                                   /* Rora */
    { PERSON "\x83\x6A\x83\x50", "nailah" },                                          /* Nike */
    { PERSON "\x83\x89\x83\x74\x83\x42\x83\x47\x83\x8B", "rafiel" },                  /* Rafieru */
    { PERSON "\x83\x58\x83\x4E\x83\x8A\x83\x7E\x83\x8B", "skrimir" },                 /* Sukurimiru */
    { PERSON "\x83\x5B\x83\x8B\x83\x4D\x83\x45\x83\x58", "zelgius" },                 /* Zerugiusu */
    { PERSON "\x83\x79\x83\x8C\x83\x41\x83\x58", "pelleas" },                         /* Pereasu */
    { PERSON "\x83\x43\x83\x59\x83\x4A", "izuka" },                                   /* Izuka */
    { PERSON "\x83\x57\x83\x8B", "jill" },                                            /* Jiru */
    { PERSON "\x83\x41\x83\x80\x83\x8A\x83\x5E", "almedha_2" },                       /* Amurita */
    { PERSON "\x83\x47\x83\x8A\x83\x93\x83\x56\x83\x41", "elincia" },                 /* Erinshia */
    { PERSON "\x83\x8B\x83\x4C\x83\x6D", "lucia" },                                   /* Rukino */
    { PERSON "\x83\x57\x83\x87\x83\x74\x83\x8C", "geoffrey" },                        /* Jofure */
    { PERSON "\x83\x8A\x83\x41\x81\x5B\x83\x6C", "leanne" },                          /* Riane */
    { PERSON "\x83\x6A\x83\x41\x83\x8B\x83\x60", "nealuchi" },                        /* Niaruchi */
    { PERSON "\x83\x77\x83\x55\x81\x5B", "heather" },                                 /* Heza */
    { PERSON "\x83\x5E\x83\x45\x83\x8D\x83\x6A\x83\x49", "tauroneo" },                /* Tauronio */
    { PERSON "\x83\x54\x83\x69\x83\x4C", "sanaki" },                                  /* Sanaki */
    { PERSON "\x83\x66\x83\x4D\x83\x93\x83\x6E\x83\x93\x83\x55\x81\x5B", "dheginsea" }, /* Deginhanza */
    { PERSON "\x83\x4A\x83\x43\x83\x6C\x83\x4D\x83\x58", "caineghis" },               /* Kainegisu */
    { PERSON "\x83\x65\x83\x42\x83\x6F\x81\x5B\x83\x93", "tibarn" },                  /* Tiban */
    { PERSON "\x83\x6C\x83\x54\x83\x89", "naesala" },                                 /* Nesara */
    { PERSON "\x83\x41\x83\x43\x83\x4E", "ike" },                                     /* Aiku */
    { PERSON "\x83\x7E\x83\x58\x83\x67", "mist" },                                    /* Misuto */
    { PERSON "\x83\x89\x83\x43", "ranulf" },                                          /* Rai */
    { PERSON "\x83\x8A\x83\x85\x83\x56\x83\x49\x83\x93", "reyson" },                  /* Ryushion */
    { PERSON "\x83\x8C\x83\x6A\x83\x93\x83\x4F", "renning" },                         /* Reningu */
    { PERSON "\x83\x86\x83\x8A\x83\x56\x81\x5B\x83\x59", "bastian" },                 /* Yurishizu */
    { PERSON "\x83\x7D\x81\x5B\x83\x56\x83\x83", "marcia" },                          /* Masha */
    { PERSON "\x83\x65\x83\x42\x83\x41\x83\x7D\x83\x67", "titania" },                 /* Tiamato */
    { PERSON "\x83\x5A\x83\x6C\x83\x8A\x83\x49", "soren" },                           /* Senerio */
    { PERSON "\x83\x56\x83\x6D\x83\x93", "shinon" },                                  /* Shinon */
    { PERSON "\x83\x4B\x83\x67\x83\x8A\x81\x5B", "gatrie" },                          /* Gatori */
    { PERSON "\x83\x49\x83\x58\x83\x4A\x81\x5B", "oscar" },                           /* Osuka */
    { PERSON "\x83\x7B\x81\x5B\x83\x8C", "boyd" },                                    /* Bore */
    { PERSON "\x83\x88\x83\x74\x83\x40", "rolf" },                                    /* Yofa */
    { PERSON "\x83\x4C\x83\x8B\x83\x8D\x83\x43", "rhys" },                            /* Kiruroi */
    { PERSON "\x83\x8F\x83\x86", "mia" },                                             /* Wayu */
    { PERSON "\x83\x50\x83\x72\x83\x93", "kieran" },                                  /* Kebin */
    { PERSON "\x83\x7D\x83\x4A\x83\x8D\x83\x74", "makalov" },                         /* Makarofu */
    { PERSON "\x83\x60\x83\x83\x83\x62\x83\x76", "brom" },                            /* Chappu */
    { PERSON "\x83\x81\x83\x4F", "meg" },                                             /* Megu */
    { PERSON "\x83\x6C\x83\x74\x83\x46\x83\x6A\x81\x5B", "nephenee" },                /* Nefeni */
    { PERSON "\x83\x58\x83\x65\x83\x89", "astrid" },                                  /* Sutera */
    { PERSON "\x83\x4A\x83\x8A\x83\x8B", "calill" },                                  /* Kariru */
    { PERSON "\x83\x45\x83\x6E\x83\x89\x83\x5F", "danved" },                          /* Uharada */
    { PERSON "\x83\x63\x83\x43\x83\x6E\x81\x5B\x83\x4E", "zihark" },                  /* Tsuihaku */
    { PERSON "\x83\x75\x83\x89\x83\x62\x83\x68", "aran" },                            /* Buraddo */
    { PERSON "\x83\x74\x83\x8A\x81\x5B\x83\x5F", "fiona" },                           /* Furida */
    { PERSON "\x83\x6E\x81\x5B\x83\x8B", "haar" },                                    /* Haru */
    { PERSON "\x83\x5A\x83\x74\x83\x46\x83\x89\x83\x93", "sephiran" },                /* Seferan */
    { PERSON "\x83\x56\x83\x4F\x83\x8B\x81\x5B\x83\x93", "sigrun" },                  /* Shigurun */
    { PERSON "\x83\x5E\x83\x6A\x83\x58", "tanith" },                                  /* Tanisu */
    { PERSON "\x83\x67\x83\x70\x83\x62\x83\x4E", "tormod" },                          /* Topakku */
    { PERSON "\x83\x80\x83\x8F\x83\x8A\x83\x80", "muarim" },                          /* Muwarimu */
    { PERSON "\x83\x72\x81\x5B\x83\x5B", "vika" },                                    /* Bize */
    { PERSON "\x83\x5C\x81\x5B\x83\x93\x83\x6F\x83\x8B\x83\x50", "stefan" },          /* Sonbaruke */
    { PERSON "\x83\x49\x83\x8A\x83\x94\x83\x40\x81\x5B", "oliver" },                  /* Oriva */
    { PERSON "\x83\x8B\x83\x4A\x83\x93", "lekain" },                                  /* Rukan */
    { PERSON "\x83\x77\x83\x62\x83\x63\x83\x46\x83\x8B", "hetzel" },                  /* Hettseru */
    { PERSON "\x83\x57\x83\x46\x83\x8B\x83\x68", "jarod" },                           /* Jerudo */
    { PERSON "\x83\x43\x83\x8C\x81\x5B\x83\x58", "ilyana" },                          /* Iresu */
    { PERSON "\x83\x74\x83\x48\x83\x8B\x83\x4A", "volke" },                           /* Foruka */
    { PERSON "\x83\x57\x83\x74\x83\x4A", "giffca" },                                  /* Jifuka */
    { PERSON "\x83\x4C\x83\x54", "kyza" },                                            /* Kisa */
    { PERSON "\x83\x8A\x83\x42\x83\x8C", "lyre" },                                    /* Rire */
    { PERSON "\x83\x8C\x83\x65", "lethe" },                                           /* Rete */
    { PERSON "\x83\x82\x83\x44\x83\x66\x83\x42", "mordecai" },                        /* Modi */
    { PERSON "\x83\x49\x83\x8B\x83\x4F", "volug" },                                   /* Orugu */
    { PERSON "\x83\x84\x83\x69\x83\x74", "janaff" },                                  /* Yanafu */
    { PERSON "\x83\x45\x83\x8B\x83\x4C", "ulki" },                                    /* Uruki */
    { PERSON "\x83\x53\x81\x5B\x83\x67", "gareth" },                                  /* Goto */
    { PERSON "\x83\x69\x81\x5B\x83\x56\x83\x8B", "nasir" },                           /* Nashiru */
    { PERSON "\x83\x43\x83\x69", "ena" },                                             /* Ina */
    { PERSON "\x83\x4E\x83\x8B\x83\x67\x83\x69\x81\x5B\x83\x4B", "kurthnaga" },       /* Kurutonaga */
    { PERSON "\x83\x89\x83\x57\x83\x83\x83\x43\x83\x49\x83\x93", "rajaion" },         /* Rajaion */
    { PERSON "\x83\x41\x83\x80\x83\x8A\x83\x5E", "almedha" },                         /* Amurita */
    { PERSON "\x8E\xBD\x8D\x95\x82\xCC\x8B\x52\x8E\x6D", "blackknight" },             /* the Black Knight */
    { PERSON "\x83\x86\x83\x93\x83\x6B", "yune" },                                    /* Yunnu */
    { PERSON "\x83\x41\x83\x58\x83\x5E\x83\x8B\x83\x65", "ashera" },                  /* Asutarute */
    { PERSON "\x83\x47\x83\x8B\x83\x69", "elena" },                                   /* Eruna */
    { 0, 0 },
};
#undef PERSON

/* The process (format: rJ_800799AC/NOTES.md). The lower half of a command word is its opcode, the upper half its
 * argument:
 *   0x2003 name of the process          0x2005 call every frame, after the script
 *   0x200F call                         0x201A call every frame, until fn_80083DC4 jumps to a label
 *   0x1001 label                        0x100A wait one frame
 *   0x2102 screen fade (kind: 2 in, 3 out, 7 over to the next picture; milliseconds)
 *   0x1104 wait for the end of the fade 0      end */
void* lbl_80388D50[] = {
    (void*)0x2003, (void*)"E_IllustRoom",
    (void*)0x100A,
    (void*)0x00032102, (void*)100,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801A2F14, /* sets the room up */
    (void*)0x2005, (void*)fn_801A2588, /* draws it */
    (void*)0x1001,                     /* 0: the list */
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801A3104,
    (void*)0x00022102, (void*)180,
    (void*)0x201A, (void*)fn_801A32BC, /* its keys */
    (void*)0x00011001,                 /* 1: the chosen picture */
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801A3898,
    (void*)0x00022102, (void*)180,
    (void*)0x201A, (void*)fn_801A39AC, /* its keys */
    (void*)0x00021001,                 /* 2: from one picture to the next */
    (void*)0x1104,
    (void*)0x00072102, (void*)250,
    (void*)0x200F, (void*)fn_801A3898,
    (void*)0x201A, (void*)fn_801A39AC,
    (void*)0x00031001,                 /* 3: the end */
    (void*)0x00032102, (void*)180,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801A3068, /* frees it */
    0,
};
#pragma pop
}
#endif

extern "C" {
static inline void Spr(int tile, f32 x, f32 y) {
    C4 c;
    C4 t;
    const u8* cp = fn_800CD204(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF;
    TexH* q = *(TexH**)fn_80006A0C(lbl_804CB94C->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB94C->arch, tile, &t, 0x11, 0, x, y, x + tw, y + th, 0.0f, 0.0f, tw, th);
}
static inline int Rows(PicRoom* g) {
    int r = g->count / 3;
    if (g->count % 3 > 0) r++;
    return r;
}

void fn_801A2588(void) {
    PicRoom* g = lbl_804CB94C;

    s16 x;
    int y;
    int t;
    const char* s;
    int i;
    int h;

    int idx;
    u16 w;
    u16 hh;
    int off;
    PicEntry* ents;
    int o;

    if (g->moveTime > 0) {
        int k = 4;
        g->moveTime--;
        t = k - lbl_804CB94C->moveTime;
        lbl_804CB94C->x = (int)fn_8017F68C(k, lbl_804CB94C->fromX, lbl_804CB94C->toX, t, k);
        lbl_804CB94C->y = (int)fn_8017F68C(k, lbl_804CB94C->fromY, lbl_804CB94C->toY, t, k);
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 100.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E164();
    Spr(0, 0.0f, 0.0f);
    fn_801BCA5C(-1.0f);
    if (lbl_804CB94C->show & 2) {
        static ClipRect clip; /* lbl_804CB958; its guard, lbl_804CB950, is what the empty constructor leaves */
        h = g->height;
        clip.x = 0;
        clip.y = 0x98;
        clip.w = 0x260;
        clip.h = h - 0x2E;
        if (g->scrollTime > 0) {
            g->scrollTime--;
            g->scroll = fn_8017F68C(0, g->scrollFrom, g->scrollTo, g->scrollLength - g->scrollTime, g->scrollLength);
        }
        Spr(2, 0.0f, 62.0f);
        fn_801BCA5C(-1.0f);
        s = fn_800D0864("MIR_NAVI_SELECT");
        fn_801BCA94();
        fn_800CB3A8(0.8f, 0.0f, 0x130 - fn_800CA3DC(s, -1, 0.8f) / 2, 0x43, 0x3E, 0, 0, s);
        Spr(1, 17.0f, 14.0f);
        fn_801BCA5C(-1.0f);
        fn_8007E154();
        fn_8007E174(0, 0x12);
        fn_8007E164();
        fn_800800D4(1);
        {
        int a = 0x3F, b = 0x82, c = 0x1E2;
        fn_80080388(a, b, c, h - 4);
        }
        fn_800804D4(0, 0, 0, 0x99);
        fn_80080308();
        fn_801BCA5C(-1.0f);
        {
        int a = 0x3B, b = 0x80, c = 0x1EA;
        fn_80070688(a, b, c, h);
        }
        {
        int k3 = 3;
        int y0 = 0x98;
        for (i = 0; i < 0x1B; i++) {
            idx = (int)((f32)k3 * (g->scroll - 1.0f) + (f32)i);
            if (idx < 0 || idx >= g->count) continue;
            ents = g->list;
            o = idx * 8;
            if (*(const char**)((u8*)ents + o) == 0) break;
            x = ((idx % 3) * 0x92 + 0x4D);
            y = (int)(28.0f * ((f32)(idx / 3) - g->scroll) + (f32)y0);
            fn_8007E154();
            fn_8007E74C(fn_801A2570, &clip);
            fn_8007E164();
            fn_80074EB4(x + 6, (s16)y + 0x14, 0x7E, 0x80);
            fn_801BCA5C(-5.0f);
            fn_801BCA94();
            if (fn_8025F6A0(*(const char**)((u8*)ents + o)) == 1) {
                fn_800CB3A8(1.0f, 0.0f, x + 0xC, y, 1, 1, 0, fn_80118C44(fn_80076F54(*fn_802600A4(*(const char**)((u8*)ents + o)))));
            } else {
                fn_800CB3A8(1.0f, 0.0f, x + 0xC, y, 0, 1, 0, "\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48"); /* six wide question marks */
            }
            fn_801BCA5C(5.0f);
            fn_8007E154();
            fn_8007E7B4();
            fn_8007E164();
        }
        }
        fn_801BCA5C(3.0f);
    }
    if (lbl_804CB94C->show & 4) {
        C4 c;
        TexH* q = *(TexH**)fn_80006A0C(lbl_804CB94C->pic, 0);
        w = q->x2;
        hh = q->x0;
        off = fn_801D09F0() ? 0x66 : 0x28;
        {
        const u8* cp = fn_800CD204(1);
        c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = cp[3];
        fn_801BC88C(lbl_804CB94C->pic, 0, &c, 0x11, 0, off, 24.0f, off + w, hh + 0x18, 0.0f, 0.0f, w, hh);
        }
    }
    if (lbl_804CB94C->show & 1) {
        fn_801BCA5C(-10.0f);
        fn_800712E8(lbl_804CB94C->x, lbl_804CB94C->y, 1);
        fn_801BCA5C(5.0f);
        fn_80072ACC(lbl_804CB94C->x + 0x45, lbl_804CB94C->y + 0xE, 0x88, 0x17, 0x19, 0x4B, 1);
        fn_801BCA5C(-5.0f);
        fn_801BCA5C(10.0f);
    }
    if (lbl_804CB94C->help[0]) fn_801C6D9C(lbl_804CB94C->help, 0xFF, 0xFF, 0);
    fn_801BCA5C(1.0f);
    {
    PicRoom* d = lbl_804CB94C;
    if (d->show & 2) {
        if (Rows(g) > 7) {
            fn_8017980C(d->bar, 0x20F, 0x88, 0xE0);
            fn_80179888(lbl_804CB94C->bar, (int)g->scroll);
            fn_8017985C(lbl_804CB94C->bar, Rows(g));
            fn_80179864(lbl_804CB94C->bar, 7);
            fn_80179854(lbl_804CB94C->bar, 95.0f);
            fn_80179A84(lbl_804CB94C->bar);
        }
    }
    }
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}
}
