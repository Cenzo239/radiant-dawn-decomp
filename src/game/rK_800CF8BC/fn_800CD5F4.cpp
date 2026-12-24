/* The game sequence: the "GameController" process, whose script runs the whole game (start-up, movie, title, file menu,
 * extras, chapters), the functions that change its next step, and the loading of the resident archives.
 *
 * With the small functions of auto/800C0000 between fn_800CD4DC and fn_800CDFA4 (its static initialiser) this is one
 * original file, 0x800CD4A4-0x800CE004. Its data is defined here: the variables, and behind fn_800CD5F4 the scripts and
 * the file name table (their strings lie between the constants of fn_800CD5F4 and those of fn_800CDE60). */
#include "game/rK_800CF8BC/types.h"
#include "game/rK_800CF8BC/procscript.h"
#include "game/rK_800CF8BC/spritesheet.h"

/* The strings of the functions are one pool in .rodata (lbl_80366184), in the order of their first use. */
#pragma pool_strings on
#pragma readonly_strings on

struct LangHost {
    u8 pad[0x1BC8];
    u8 lang;
};
/* The GameController process. */
struct GameState {
    u8 pad[0x60];
    int state;  /* 0x60 label of the script to go on with (fn_800CD508) */
    int next;   /* 0x64 chapter to go to */
};
struct SaveHdr {
    u32 mode : 30;
    u32 kind : 2;
    u8 pad4[6];
    u8 xA;
};
struct SaveData {
    u8 pad[0xC];
    u8 xC;
    u8 padD[0x9A - 0xD];
    s8 x;
    s8 y;
};
struct ChapReq {
    u8 pad[0x36];
    u8 chapter;
    u8 kind;
};

extern "C" {
extern SaveData lbl_803CAB38;
extern SaveData lbl_803CA870;
extern u8 lbl_803CB770[];
extern u8 lbl_803E7290[]; /* IconSheet24 */
extern u8 lbl_803E72D8[]; /* IconSheet32 */
extern const char* lbl_8037AB10[];
extern char lbl_804CA0C0[8];
extern u8 lbl_804CB6C0[8];

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_803832E0[];
extern const char* lbl_80383960[][2];
extern void* lbl_804CB704;
extern void* lbl_804CB708;
#else
extern void* lbl_803832E0[0x1A0];

/* The variables of the file, .sbss 0x804CB700-0x804CB718. */
u32 lbl_804CB700;   /* debug and run flags, tested all over the game; set up by fn_800CDFA4 */
void* lbl_804CB704; /* window rectangles of the current language (lbl_80383960) */
void* lbl_804CB708; /* "s/rect.bin" */
u64 lbl_804CB710;   /* OSTime of the last timing mark (fn_800CDF54, fn_800CDF7C); symbols.txt splits it in two words */
#endif

int fn_801D09F0();
GameState* fn_80083B84(void*);
void fn_80067EE8();
u32 OSGetResetCode();
LangHost* fn_8024BC94();
void* fn_80075FB4(const char*, int);
void fn_8023F1A0(const char*, int);
void fn_8009CF5C();
void fn_80165718();
void fn_800C3CF0(void*);
void fn_800C9F0C();
void fn_8006DECC();
void fn_80290D04(char*, int, const char*, ...);
void fn_8012CB70();
void fn_8009CF6C();
void fn_8014C838();
void fn_8000F748(int);
void fn_80011680();
void fn_80010AB8();
void fn_80109B18(const char*, const char*, const char*, const char*);
void fn_80165728();
void fn_801C864C();
void fn_801C9E98();
void fn_800C3D30(void*);
void fn_800C4210();
void fn_800C7850();
void fn_800C9FA4();
void fn_8006DF48();
void fn_80263AB4();
void fn_80075D78(const char*);
void fn_80066070(void*);
void fn_80068A58();
SaveHdr* fn_80060728(SaveData*);
ChapReq* fn_8024BCA0();
void fn_8023FC0C();
void fn_80150990();
void fn_80061584(SaveData*, int);
void fn_8006132C(SaveData*);
void fn_80044654();
void fn_80061098();
void fn_8024BCAC();
int fn_801D3FFC();
void fn_8012CC80();
void fn_800620A8(SaveData*, f32, f32);
void fn_8012FF30();
void fn_8012CBF0();
void fn_801097FC(SaveHdr*);
void fn_802512C4(f32);
void fn_8025095C(f32, f32);
void fn_80250A08(f32, f32);
void fn_80250D64(s8, f32, f32);
void fn_80250E38(s8, f32, f32);
void fn_80250F0C(s8, f32, f32);
void fn_80250FE0(s8, f32, f32);
void fn_80257C18(void*);
int fn_800CD7F4(void*);
void fn_800453B4(SaveData*, int);
void* fn_800D4188(const char*, void*);
void fn_801E74CC();
void fn_8024B654(void*);
int fn_80257340(const char*, u32);

#define SetState(v)                             \
    {                                           \
        GameState* g = fn_80083B84(lbl_803832E0); \
        g->state = (v);                         \
    }

void
#if TARGET_PC
*
#endif
fn_800CD4A4(int s) {
#if TARGET_PC
    GameState* g = fn_80083B84(lbl_803832E0);
    g->state = s;
    return g;
#else
    fn_80083B84(lbl_803832E0)->state = s;
#endif
}

void fn_800CD548(int s) {
    fn_80083B84(lbl_803832E0)->next = s;
}

void fn_800CD5F4() {
    ChapReq* r = fn_8024BCA0();
    fn_8023FC0C();
    fn_80150990();
    switch (r->kind) {
    case 0:
        break;
    case 10:
        fn_80060728(&lbl_803CAB38)->kind = 1;
        fn_80061584(&lbl_803CAB38, r->chapter);
        fn_8006132C(&lbl_803CAB38);
    case 4:
    case 9:
        SetState(0xB);
        break;
    case 11:
        fn_80044654();
        fn_80061098();
        fn_8024BCAC();
        SetState(0xE);
        break;
    case 5:
    case 6:
    case 7:
        fn_80044654();
        fn_80061098();
        fn_8024BCAC();
        SetState(0x14);
        break;
    case 1:
    case 12:
        fn_80044654();
        fn_80061098();
        fn_8024BCAC();
        if (fn_801D3FFC() == 0) {
            fn_8012CC80();
            SetState(0x11);
        } else {
            fn_800620A8(&lbl_803CAB38, lbl_803CAB38.x, lbl_803CAB38.y);
            fn_8012FF30();
            SetState(0x18);
        }
        break;
    case 2:
    case 13:
        fn_80044654();
        fn_80061098();
        fn_8024BCAC();
        SetState(0x19);
        break;
    case 3:
        r->kind = 4;
        fn_8012CBF0();
        SetState(0xB);
        break;
    case 8:
        SetState(0x15);
        break;
    }
    fn_801097FC(fn_80060728(&lbl_803CAB38));
}

#if !TARGET_PC
/* What the scripts call. Every function gets the GameController process (those declared without a parameter ignore it);
 * the ones that open a menu or a movie make it the parent of their own process. */
void fn_800CD508(GameState*);
void fn_800CD580();
void fn_800CD5F0();
int fn_800CD878();
void fn_800CD888(void*);
void fn_800CD8D0(void*);
void fn_800CD8D4();
int fn_800CD920();
void fn_800CD960();
void fn_800CD96C();
void fn_800CD9AC();
void fn_800CD9F0();
void fn_800CDA94(void*);
void fn_800CDCEC();
void fn_800CDE60();
void fn_800CDF00();
void fn_8002274C();
void fn_80044530(void*);
void fn_80044588(void*);
void fn_80044924(void*);
void fn_800449FC();
void fn_800581F4(void*);
void fn_8005D828();
void fn_8005D838();
void fn_80063858();
void fn_80063A80();
void fn_8008BD9C();
int fn_8009C47C();
void* fn_8009C4BC(void*);
void fn_8009E080();
void fn_8012D6FC();
void fn_8012D744();
void fn_8012D820();
void fn_8012DDBC();
void fn_8012E120(void*);
void fn_8012E254(void*);
void fn_801507EC();
void fn_80175E04(void*);
void fn_8019F7CC(void*);
void fn_8019F85C(void*);
void fn_8019F964(void*);
void fn_8019F9FC(void*);
void fn_801A3F9C(void*);
void fn_801AB618(void*);
void fn_801AD46C();
void fn_801B0000(void*);
void fn_801B0054(void*);
void fn_801B5D68();
void* fn_801D3D78(void*);
void fn_801D3FE8();
void fn_801D4018();
void fn_801D4028();
void fn_8023FC00();
void fn_8024B4D4(void*);
void fn_8026A334();
void fn_8026A340();
void* fn_8026B958(void*);
void fn_8026C17C(void*);
void* fn_8026C1B8(void*);
void fn_8026FB6C(void*);
void fn_8027D60C(void*);
void fn_8027D668(void*);
void fn_80282848(void*);
void fn_8028BC34();
void fn_8028BC44();

#pragma push
#pragma pool_strings off /* the strings of the tables are objects of their own */
/* The side trip question at the start of a chapter. */
void* lbl_803832A8[14] = {
    PS_NAME("E_SideTripAsk"),
    PS_ON_END(fn_800CD8D4),
    PS_CALL(fn_800CD888),
    PS_FADE(0, 0),
    PS_CALL(fn_800CD8D0),
    PS_YIELD,
    PS_FADE(1, 0),
    PS_END,
};

/* The steps of the game. Other files choose the next one with fn_800CD4A4 or a goto. The two timing marks say "game
 * initialisation start" and "game initialisation complete" (Shift-JIS). */
void* lbl_803832E0[0x1A0] = {
    PS_NAME("GameController"),
    PS_ON_IDLE(fn_800CD960),
    PS_LABEL(0x5491),
    PS_TIME_START("\x83\x51\x81\x5B\x83\x80\x8F\x89\x8A\xFA\x89\xBB\x8A\x4A\x8E\x6E"),
    PS_CALL(fn_8028BC34),
    PS_CALL(fn_8008BD9C),
    PS_GOTO_IF(1, fn_800CD920), /* after a reset */
    PS_FADE(1, 0),
    PS_LABEL(0),
    PS_CALL(fn_80175E04),
    PS_YIELD,
    PS_LABEL(1),
    PS_YIELD,
    PS_CALL(fn_8028BC44),
    PS_CALL(fn_800CDA94),
    PS_CALL(fn_8024B4D4),
    PS_CALL(fn_8026A334),
    PS_CALL(fn_800CDE60),
    PS_CALL(fn_8002274C),
    PS_CALL(fn_800CD96C),
    PS_TIME_END("\x83\x51\x81\x5B\x83\x80\x8F\x89\x8A\xFA\x89\xBB\x8A\xAE\x97\xB9"),
    PS_GOTO_IF(2, fn_800CD920),
    PS_LABEL(3),
    PS_HEAP("MOVIE", 0x800000),
    PS_CALL(fn_8026C1B8),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,

    PS_LABEL(2), /* load the resident files */
    PS_CALL(fn_800CDCEC),
    PS_CALL(fn_800CDF00),
    PS_LABEL(5), /* title (GameState::state says what follows) */
    PS_CALL(fn_8023FC00),
    PS_CALL(fn_8023FC0C),
    PS_CALL(fn_800CD9AC),
    PS_HEAP("TITLE", 0x800000),
    PS_CALL(fn_8026C17C),
    PS_YIELD,
    PS_FADE(0, 0),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_CALL(fn_800CD508),
    PS_LABEL(0x30),
    PS_YIELD,
    PS_HEAP("INTRO", -1),
    PS_CALL(fn_8026B958),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_YIELD,
    PS_CALL(fn_8026A340),
    PS_CALL(fn_800CD508),
    PS_LABEL(0x31),
    PS_GOTO(5),
    PS_LABEL(4), /* movie, then the title */
    PS_HEAP("MOVIE", 0x800000),
    PS_WAIT_SOUND,
    PS_CALL(fn_8026C1B8),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(5),
    PS_LABEL(6),
    PS_GOTO(5),

    PS_LABEL(7), /* file menu */
    PS_CALL(fn_8026A334),
    PS_HEAP("FILEMENU", 0x400000),
    PS_CALL(fn_8019F7CC),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_CALL(fn_800CD508),
    PS_LABEL(8), /* file menu, opened again after an extra */
    PS_HEAP("FILEMENU", 0x400000),
    PS_CALL(fn_8019F9FC),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_CALL(fn_800CD508),
    PS_LABEL(0x1E),
    PS_GOTO(5),

    PS_LABEL(0x22), /* trial maps */
    PS_HEAP("TrialMenu", 0x100000),
    PS_CALL(fn_801B0000),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_CALL(fn_800CD508),
    PS_LABEL(0x24),
    PS_HEAP("TrialMenu", 0x100000),
    PS_CALL(fn_801B0054),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),

    PS_LABEL(0x25), /* the extras */
    PS_WAIT_SOUND,
    PS_HEAP("SoundRoom", 0x400000),
    PS_CALL(fn_8026FB6C),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),
    PS_LABEL(0x26),
    PS_WAIT_SOUND,
    PS_HEAP("MovieRoom", 0x400000),
    PS_CALL(fn_801AB618),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),
    PS_LABEL(0x27),
    PS_WAIT_SOUND,
    PS_HEAP("ConversationRoom", 0x100000),
    PS_CALL(fn_8027D60C),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),
    PS_LABEL(0x28),
    PS_WAIT_SOUND,
    PS_HEAP("ConversationRoomFe8", 0x400000),
    PS_CALL(fn_8027D668),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),
    PS_LABEL(0x29),
    PS_WAIT_SOUND,
    PS_HEAP("RecordRoom", 0x400000),
    PS_CALL(fn_80282848),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),
    PS_LABEL(0x2A),
    PS_HEAP("IllustRoom", 0x600000),
    PS_CALL(fn_801A3F9C),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(8),
    PS_LABEL(0x2C),
    PS_GOTO(8),

    PS_LABEL(0x23), /* start of a trial map: the chapter in GameState::next */
    PS_CALL(fn_800CD580),
    PS_LABEL(0x1F),
    PS_LABEL(0x20),
    PS_LABEL(0x21), /* a file was loaded: the step it was saved in */
    PS_WAIT_SOUND,
    PS_CALL(fn_800CD5F4),
    PS_CALL(fn_800CD508),
    PS_LABEL(0x1D), /* new game */
    PS_CALL(fn_800CD5F0),
    PS_GOTO(0xB),

    PS_LABEL(0xB), /* chapter */
    PS_WAIT_SOUND,
    PS_GOTO_IFNOT(0xC, fn_800CD878),
    PS_RUN(lbl_803832A8),
    PS_YIELD,
    PS_GOTO_RESULT9(0x16),
    PS_LABEL(0xC),
    PS_PHASE(0xB),
    PS_GOTO_IF(0x1B, fn_8009C47C),
    PS_CALL(fn_80044654),
    PS_CALL(fn_80061098),
    PS_CALL(fn_80063858),
    PS_CALL(fn_80063A80),
    PS_LABEL(0xD),
    PS_CALL(fn_801507EC),
    PS_EVENT("Opening0"),
    PS_YIELD,
    PS_LABEL(0xF),
    PS_GOTO_NO_EVENT(0x10, "Opening1"),
    PS_PHASE(0xC),
    PS_LABEL(0x11),
    PS_CALL(fn_8012E120),
    PS_CALL(fn_8012E254),
    PS_CALL(fn_8012DDBC),
    PS_CALL(fn_801D3D78),
    0, /* [0x10F] PS_SLEEP(30), written by fn_800CDFA4 */
    PS_GOTO_IF(0x10, fn_801D3FFC),
    PS_EVENT("Opening1"),
    PS_YIELD,
    PS_LABEL(0x10),
    PS_CALL(fn_801D3FE8),
    PS_GOTO_NO_EVENT(0x13, "Opening2"),
    PS_PHASE(0xD),
    PS_LABEL(0x12),
    PS_CALL(fn_8012E120),
    PS_CALL(fn_8012E254),
    PS_CALL(fn_8012DDBC),
    PS_CALL(fn_800581F4),
    0, /* [0x124] PS_SLEEP(30), written by fn_800CDFA4 */
    PS_CALL(fn_801B5D68),
    PS_CALL(fn_801AD46C),
    PS_EVENT("Opening2"),
    PS_YIELD,
    PS_PHASE(4),
    PS_LABEL(0x13), /* map */
    PS_CALL(fn_8012D6FC),
    PS_CALL(fn_8012D744),
    PS_CALL(fn_8012D820),
    PS_CALL(fn_8023FC00),
    PS_CALL(fn_80044530),
    PS_YIELD,
    PS_CALL(fn_800CD508),
    PS_LABEL(0xE),
    PS_CALL(fn_800CD9F0),
    PS_FADE(1, 0),
    PS_YIELD,
    PS_CALL(fn_800CD508),
    PS_LABEL(0x15),
    PS_FADE(2, 500),
    PS_CALL(fn_80044654),
    PS_CALL(fn_80061098),
    PS_CALL(fn_80044588),
    PS_YIELD,
    PS_CALL(fn_800CD508),
    PS_LABEL(0x18),
    PS_CALL(fn_801D4018),
    PS_FADE(1, 0),
    PS_YIELD,
    PS_CALL(fn_801D4028),
    PS_CALL(fn_801D3FE8),
    PS_YIELD,
    PS_GOTO(0x11),
    PS_LABEL(0x19),
    PS_CALL(fn_8005D828),
    PS_FADE(1, 0),
    PS_YIELD,
    PS_CALL(fn_8005D838),
    PS_CALL(fn_801D3FE8),
    PS_YIELD,
    PS_GOTO(0x12),

    PS_LABEL(0x16), /* save menu, then the chapter */
    PS_PHASE(9),
    PS_HEAP("FILEMENU", 0x200000),
    PS_CALL(fn_8019F85C),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_GOTO(0xB),
    PS_LABEL(0x17), /* save menu, then the map again */
    PS_CALL(fn_8009E080),
    PS_HEAP("FILEMENU", 0x200000),
    PS_CALL(fn_8019F85C),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_CALL(fn_80044654),
    PS_CALL(fn_80044924),
    PS_CALL(fn_800449FC),
    PS_GOTO(0x13),
    PS_LABEL(0x14),
    PS_CALL(fn_80044924),
    PS_CALL(fn_800449FC),
    PS_GOTO(0x13),

    PS_LABEL(0x1B), /* the chapter is "CFINAL": the ending and the save menu, then the movie */
    PS_CALL(fn_8009C4BC),
    PS_HEAP("FILEMENU", 0x200000),
    PS_CALL(fn_8019F964),
    PS_YIELD,
    PS_WAIT_RENDER,
    PS_HEAP_CLOSE,
    PS_CALL(fn_8023FC00),
    PS_CALL(fn_8023FC0C),
    PS_GOTO(4),
    PS_LABEL(0x1C),
    PS_GOTO(5),
    PS_LABEL(0x2E),
    PS_GOTO(5),
    PS_END,
};

/* The window rectangles, per language: 4:3 and wide screen (fn_801D09F0). */
const char* lbl_80383960[7][2] = {
    {"window/RectDesc.bin", "window/RectDesc_w.bin"},
    {"window/RectDesc_en.bin", "window/RectDesc_en_w.bin"},
    {"window/RectDesc_de.bin", "window/RectDesc_de_w.bin"},
    {"window/RectDesc_fr.bin", "window/RectDesc_fr_w.bin"},
    {"window/RectDesc_es.bin", "window/RectDesc_es_w.bin"},
    {"window/RectDesc_it.bin", "window/RectDesc_it_w.bin"},
    {"window/RectDesc_en.bin", "window/RectDesc_en_w.bin"},
};
#pragma pop
#endif

void fn_800CD888(void* parent) {
    fn_800453B4(&lbl_803CA870, 0);
    fn_800D4188("RID_MASK", parent);
}

void fn_800CD8D4() {
    switch (lbl_803CA870.xC) {
    case 0:
        fn_80067EE8();
        SetState(0xB);
        break;
    default:
        break;
    }
}

int fn_800CD920() {
    if ((OSGetResetCode() >> 31) == 0) {
        return 0;
    }
    return !(OSGetResetCode() & 0x10000);
}

void fn_800CDA94(void* parent) {
    fn_80075FB4("FE10Conversation.cms", 0xA0);
    fn_801E74CC();
    fn_8024B654(parent);
}

void fn_800CDADC() {
    s8 lang = fn_8024BC94()->lang;
    lbl_804CB704 = fn_80075FB4(lbl_80383960[lang][fn_801D09F0()], 0xC20);
    lbl_804CB708 = fn_80075FB4("s/rect.bin", 0xC20);
}

static inline const char* langDir() {
    s8 l = fn_8024BC94()->lang;
    return l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0;
}

void fn_800CDB98() {
    char buf[0x40];
    fn_8009CF5C();
    fn_8023F1A0("FE10Data.cms", 0xC20);
    fn_8023F1A0("FE10Anim.cms", 0xC20);
    fn_8023F1A0("FE10Effect.cms", 0xC20);
    fn_80165718();
    fn_800C3CF0(lbl_804CB6C0);
    fn_800C9F0C();
    fn_8006DECC();
    ((SpriteSheet*)lbl_803E7290)->request();
    ((SpriteSheet*)lbl_803E72D8)->request();
    {
        s8 lang = fn_8024BC94()->lang;
        fn_8023F1A0(lbl_80383960[lang][fn_801D09F0()], 0xC20);
    }
    fn_8023F1A0("s/rect.bin", 0xC20);
    fn_8023F1A0("dictionaryF.bin", 0xC00);
    fn_8023F1A0("FE10Growth.cms", 0xCA0);
    fn_8023F1A0("FE10Conversation.cms", 0xCA0);
    fn_80290D04(buf, 0x40, "mess/%s%s", langDir(), "common.m");
    fn_8023F1A0(buf, 0xC00);
}

void fn_800CDCEC() {
    char buf[0x40];
    fn_8012CB70();
    fn_8009CF6C();
    fn_8014C838();
    fn_8000F748(0x400);
    fn_80011680();
    fn_80010AB8();
    fn_80109B18("FE10Data.cms", "FE10Anim.cms", "FE10Effect.cms", "FE10Growth.cms");
    fn_80165728();
    fn_801C864C();
    fn_801C9E98();
    fn_800C3D30(lbl_804CB6C0);
    fn_800C4210();
    fn_800C7850();
    fn_800C9FA4();
    fn_8006DF48();
    ((SpriteSheet*)lbl_803E7290)->load();
    ((SpriteSheet*)lbl_803E72D8)->load();
    {
        s8 lang = fn_8024BC94()->lang;
        lbl_804CB704 = fn_80075FB4(lbl_80383960[lang][fn_801D09F0()], 0xC20);
    }
    lbl_804CB708 = fn_80075FB4("s/rect.bin", 0xC20);
    fn_80263AB4();
    fn_80290D04(buf, 0x40, "mess/%s%s", langDir(), "common.m");
    fn_80075D78(buf);
    fn_80066070(lbl_803CB770);
    fn_80068A58();
    fn_80060728(&lbl_803CAB38)->xA = 0x40;
}

void fn_800CDE60() {
    int i;
    fn_802512C4(0.0f);
    fn_8025095C(0.0f, 0.0f);
    fn_80250A08(0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        fn_80250D64(i, 1.0f, 0.0f);
        fn_80250E38(i, 1.0f, 0.0f);
        fn_80250F0C(i, 1.0f, 0.0f);
        fn_80250FE0(i, 1.0f, 0.0f);
    }
    fn_80257C18(fn_800CD7F4);
}

void fn_800CDF00() {
    fn_80257340("SND_GROUP_FE10SOUND_ALL", 0x10000);
    fn_80257340("SND_GROUP_FE10SOUND_BTL", 0x10000);
}
}
