/* Confirm dialog (E_SysMessWin): open it with one or two texts, and close it from outside. */
#include "game/rN_8025EEF0/confirm_dialog.h"

#pragma use_lmw_stmw on

extern "C" {

extern void* lbl_80392C18[];

/* One text; the cursor starts on `choice`, and only YES has a sound of the caller's */
void fn_8028392C(char* text, int choice, const char* yesSound, u8 icon, void* parent, int kind) {
    const char* s = "SFX_SYS_CANCEL1";
    if (kind == 1) {
        fn_80081050(lbl_80392C18, parent);
    } else {
        fn_80081194(lbl_80392C18, parent);
    }
    lbl_804CC0B0[0] = text;
    lbl_804CC0B0[1] = 0;
    lbl_804CC0C4 = choice;
    lbl_804CC0B8 = yesSound;
    lbl_804CC0BC = s;
    lbl_804CC0C0 = s;
    lbl_804CC0C8 = icon;
    lbl_804CC0CA = kind;
}

void fn_802839C4(char* text, char* text2, int choice, const char* yesSound, const char* noSound, const char* cancelSound,
                 u8 icon, void* parent, int kind) {
    if (kind == 1) {
        fn_80081050(lbl_80392C18, parent);
    } else {
        fn_80081194(lbl_80392C18, parent);
    }
    lbl_804CC0B0[0] = text;
    lbl_804CC0B0[1] = text2;
    lbl_804CC0C4 = choice;
    lbl_804CC0B8 = yesSound;
    lbl_804CC0BC = noSound;
    lbl_804CC0C0 = cancelSound;
    lbl_804CC0C8 = icon;
    lbl_804CC0CA = kind;
}

static inline BOOL procFound(void* c) { return fn_80083B84(c) != 0; }

/* Start closing the dialog if it is open. The jump is meant for the label at the end of the script, but that one is
   0x3E7, and fn_80083DC4 compares all 16 bits: it finds no label 0xE7 and leaves the process where it is. */
void fn_80283A58(void) {
    if (procFound(lbl_80392C18)) {
        lbl_80430920.state = 300;
        lbl_80430920.fl = 0;
        fn_80083DC4(fn_80083B84(lbl_80392C18), 0xE7);
    }
}

}
