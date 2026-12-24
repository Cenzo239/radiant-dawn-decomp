/* The epilogue (process "EpilogueProc", 0x8026FD38..0x8027247C): one character after the other, the portrait and the text
 * at the left and at the right in turn. The script and the virtual tables stand in fn_8026FD38.cpp.
 *
 * Each string of the callbacks is a separate writable object, repeats kept, behind the tables (0x80392774..0x80392840).
 * That is what the compiler makes of string literals in inline functions that are not static, so this code is in-class
 * members here; the order of the members decides the order of the strings. In the original the script probably named the
 * members themselves. */
#ifndef RN_8025EEF0_EPILOGUE_H
#define RN_8025EEF0_EPILOGUE_H
#include "game/rN_8025EEF0/calls.h"

extern "C" {
void fn_800068A0(void* p, const char* s);       /* load a texture file */
void fn_80251838(int a, const char* s, f32 v);  /* play music */
u32* fn_80077064(const char* s);                /* a symbol of a loaded .bin file */
u8* fn_8012CE54(const char* s);                 /* the unit of a character, 0: never joined */
u8* fn_8010B1D8(const char* s);                 /* the character itself */
extern const char* lbl_80392590[7];             /* message file per language (fn_8026FE48.cpp) */
}

/* "EPILOGUE_DATA" of FE10Epilogue.bin: the number of characters, then one entry for each. The texts are message ids. */
struct EpilogueEntry {
    const char* id;     /* 0x00 the character */
    const char* m4;     /* 0x04 text of a character who is alive */
    const char* m8;     /* 0x08 text of a character who fell, unit flag 0x20 set */
    const char* mC;     /* 0x0C text of a character who fell */
    const char* m10;    /* 0x10 if this is the support partner (level 3 or more), the text is m14 */
    const char* m14;
    const char* m18;    /* 0x18 while this character is alive, the text is m1C */
    const char* m1C;
    const char* m20;    /* 0x20 if this character fell, the text is m24 */
    const char* m24;
    u8 x28;             /* 0x28 shown also when the character never joined */
    u8 pad29[3];
};
struct EpilogueTable { u32 n; EpilogueEntry e[1]; };

class EpilogueProc {
public:
    u8 pad0[0x30];
    void* x30;          /* FE10Epilogue.bin */
    void* x34;          /* the message file */
    void* x38;          /* window/epilogue.cms */
    u32 x3C;            /* the next entry of EPILOGUE_DATA */
    int x40;            /* the side of the character on show: 0 or 1 */

    void PlayMusic(int fade) { fn_80251838(1, "BGM_EVT_IKE1", fade); }

    void Request() {
        fn_8023F1A0("FE10Epilogue.bin", 0);
        fn_8023F1A0(lbl_80392590[(s8)fn_8024BC94()[0x1BC8]], 0);
        fn_8023F1A0("window/epilogue.cms", 0);
    }

    void WaitForFiles() {
        if (fn_8023F880("FE10Epilogue.bin") != 0) {
            if (fn_8023F880(lbl_80392590[(s8)fn_8024BC94()[0x1BC8]]) != 0) {
                if (fn_8023F880("window/epilogue.cms") != 0) {
                    fn_80083B78(this);
                }
            }
        }
    }

    void Open() {
        x30 = fn_80075D78("FE10Epilogue.bin");
        x34 = fn_80075D78(lbl_80392590[(s8)fn_8024BC94()[0x1BC8]]);
        fn_800068A0(&x38, "window/epilogue.cms");
    }

    /* for fn_8027163C, which goes to the next character */
    u32* Table() { return fn_80077064("EPILOGUE_DATA"); }

    /* Is there one more character to show? */
    BOOL HasNext() {
        u32 i;
        u8* b;
        u8* a;
        u32* tbl;
        EpilogueEntry* e;

        tbl = fn_80077064("EPILOGUE_DATA");
        i = x3C;
        a = 0;
        b = 0;
        e = &((EpilogueTable*)tbl)->e[i];
        for (; i < *tbl; e++, i++) {
            a = fn_8012CE54(e->id);
            if (a != 0) {
                break;
            }
            if (e->x28 != 0) {
                b = fn_8010B1D8(e->id);
                break;
            }
        }
        BOOL r = 0;
        if (a != 0 || b != 0) {
            r = 1;
        }
        return r;
    }

    void Before() { fn_8009E554((void*)"BeforeEpilogue", this); }
    void After() { fn_8009E554((void*)"AfterEpilogue", this); }
};

#endif
