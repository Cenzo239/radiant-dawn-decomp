/* Input of the on-screen string editor, called every frame by its process script (lbl_803904D0, fn_8022DE0C.cpp):
 *   fn_8022D508 (0x490, label 2)  the command column: characters, delete, back, decide
 *   fn_8022D9E0 (0x390, label 4)  the character grid
 * Child 0 is the editor window; its children are the text line (0x80) and the character grid (0x81).
 * The strings are literals (pool lbl_80372034, string_editor.h). Exact; names and fields are guesses. */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/string_editor.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);  /* child widget by id */
void fn_80083B78(void*);             /* next command of the script */
void fn_80083DC4(void*, int);        /* goes to a label of the script */
void fn_80253EE4(const char*, f32);  /* plays a sound */
void fn_800453B4(void*, int);        /* sets the answer of the window */
void fn_8022B758(void*, const char*); /* the text line: sets the text */
void fn_8022B9B8(void*, int);        /* cursor to the left */
void fn_8022BA6C(void*, int);        /* cursor to the right */
void fn_8022BB24(void*);             /* removes the character at the cursor */
int fn_801A2224(void*);
void fn_801A1CFC(void*);
#if TARGET_PC
FE10_PROTO void fn_801A1DCC(void*, p32arg, f32, f32);
FE10_PROTO void fn_801A1AC4(void*, void*, p32arg, f32, f32);
FE10_PROTO p32ret fn_8022A87C(void*);
FE10_PROTO void fn_8022B880(void*, p32arg);
FE10_PROTO void fn_8022BC00(void*, p32arg);
#else
void fn_801A1DCC(void*, int, f32, f32);
void fn_801A1AC4(void*, void*, int, f32, f32);
u32 fn_8022A87C(void*);              /* the grid: the character at the cursor */
void fn_8022B880(void*, int);        /* copies the text out */
void fn_8022BC00(void*, u32);        /* writes a character at the cursor */
#endif
struct Ms { u32 fl; u8 p[0x100]; };
extern Ms lbl_8041EB20;              /* the help window */
extern u8 lbl_803CA870[0x130];
extern VO0N* lbl_804CB5B8;

struct XY { s16 x, y; };
/* The position v4C returns in one register. */
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
/* The virtual functions of the window and of the grid. */
class Ed {
public:
    virtual int v08(); virtual int v0C(); virtual void* v10(int, int); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(void*); virtual int v2C(); virtual int v30(int); virtual int v34();
    virtual int v38(int); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual u32 v4C();
};
/* The process: where the text goes, and the initial text as a std::string (its characters are inside it while a44 is
 * positive). */
struct EditProc { u8 p[0x40]; int out; u32 a44; const char* a48; const char* a4c; };
static inline const char* initial(EditProc* s) { return (s->a44 >> 31) == 0 ? (char*)s + 0x45 : s->a4c; }
void fn_8022D508(EditProc* s) {
/*P*/
    Ed* a;
    void* b;
    int cur;
    int k;
/*E*/
    a = (Ed*)fn_801E5640(s, 0, 0);
    b = a->v10(0x80, 0);
    a->v38(1);
    cur = a->v34();
    a->v28(s);
    if ((s16)cur != (s16)a->v34()) {
        cur = a->v34();
        if (fn_801A2224(&lbl_8041EB20) != 0) {
            XY q = mk(a->v4C());
            int v = a->v48();
            f32 x = q.x; f32 y = q.y;
            fn_801A1DCC(&lbl_8041EB20, v, x, y);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        {
            int r = -1;
            switch ((s16)a->v34()) { case 0: r = 0; default: break; }
            if (r >= 0) {
                fn_80083B78(s);
            } else {
                switch ((s16)cur) {
                case 1:
                    fn_8022BB24(b);
                    break;
                case 2: {
                    const char* n = initial(s);
                    fn_8022B758(a->v10(0x80, 0), n);
                    break;
                }
                case 3: {
                    u32 out;
                    Ed* z = (Ed*)fn_801E5640(s, 0, 0);
                    out = s->out;
                    { void* w = z->v10(0x80, 0); fn_8022B880(w, out); }
                    fn_800453B4(lbl_803CA870, 0x80);
                    fn_80083DC4(s, 5);
                    break;
                }
                }
            }
        }
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
    } else if ((k & 0x1000040) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_8022B9B8(b, 0);
    } else if ((k & 0x2000100) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_8022BA6C(b, 0);
    } else if ((k & 0x4000) && fn_801A2224(&lbl_8041EB20) == 0) {
        a->v30(3);
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        XY q = mk(a->v4C());
        int v = a->v48();
        f32 x = q.x; f32 y = q.y;
        fn_801A1AC4(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_80253EE4("SFX_SYS_MISS1", 0.0f);
    }
}
void fn_8022D9E0(void* s) {
/*P*/
    Ed* a;
    void* b;
    Ed* c;
    u32 cur;
    int k;
/*E*/
    a = (Ed*)fn_801E5640(s, 0, 0);
    b = a->v10(0x80, 0);
    c = (Ed*)a->v10(0x81, 0);
    cur = fn_8022A87C(c);
    a->v28(s);
    if (cur != fn_8022A87C(c)) {
        cur = fn_8022A87C(c);
        if (fn_801A2224(&lbl_8041EB20) != 0) {
            XY q = mk(c->v4C());
            int v = c->v48();
            f32 x = q.x; f32 y = q.y;
            fn_801A1DCC(&lbl_8041EB20, v, x, y);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_8022BC00(b, cur);
        fn_8022BA6C(b, 0);
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
    } else if ((k & 0x1000040) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_8022B9B8(b, 0);
    } else if ((k & 0x2000100) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_8022BA6C(b, 0);
    } else if ((k & 0x4000) && fn_801A2224(&lbl_8041EB20) == 0) {
        a->v30(3);
        fn_80083B78(s);
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        XY q = mk(c->v4C());
        int v = c->v48();
        f32 x = q.x; f32 y = q.y;
        fn_801A1AC4(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    } else if ((k & 0x800) && fn_801A2224(&lbl_8041EB20) == 0) {
        fn_80083B78(s);
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
    }
}
}
