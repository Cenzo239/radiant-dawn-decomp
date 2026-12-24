/* The trial maps: the two states of the menu, the list of the maps and the window that asks about the chosen one. */
#include "game/rF_8017F400/u_801ADE00.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D68C) */
extern "C" {
extern const char* fn_800D0864(const char*); /* text of a message */
/* the pictures of the buttons */
#if TARGET_PC
extern FE10_PROTO char * fn_800CEC24(void);
extern FE10_PROTO char * fn_800CEB4C(void);
extern FE10_PROTO char * fn_800CF3A4(void);
extern FE10_PROTO char * fn_800CF470(void);
#else
extern int fn_800CEC24(void);
extern int fn_800CEB4C(void);
extern int fn_800CF3A4(void);
extern int fn_800CF470(void);
#endif
extern int fn_80290DDC(char*, const char*, ...); /* sprintf */
extern void fn_80253EE4(const char*, f32); /* sound effect */
#pragma use_lmw_stmw on
/* the list */
void fn_801AEB78(TrialMenuProc* p) {
    TrialMenu* m = p->menu;
    m->confirm = 0;
    m->cursor[0].show = 1;
    m->cursor[0].active = 1;
    m->cursor[0].x = 0x31;
    m->cursor[0].y = m->cursor[0].sel * 0x18 + 0x78;
    m->cursor[1].show = 0;
    fn_80290DDC(m->help, "%s%s %s%s %s%s", fn_800CF3A4(), fn_800D0864("MTM_SELECT"), fn_800CEB4C(), fn_800D0864("MTM_DECIDE"), fn_800CEC24(), fn_800D0864("MTM_RETURN"));
}
#pragma use_lmw_stmw off
/* the window */
void fn_801AEDC4(TrialMenuProc* p) {
    TrialMenu* m = p->menu;
    m->confirm = 1;
    m->cursor[0].active = 0;
    m->cursor[1].show = 1;
    m->cursor[1].active = 1;
    m->cursor[1].sel = 0;
    m->cursor[1].x = 0x1C2;
    m->cursor[1].y = 0x3D;
    fn_801ADE00(m);
    fn_80253EE4("SFX_SYS_ATT_WINDOW_OPEN1", 0.0f);
    fn_80290DDC(m->help, "%s%s %s%s %s%s", fn_800CF470(), fn_800D0864("MTM_SELECT"), fn_800CEB4C(), fn_800D0864("MTM_DECIDE"), fn_800CEC24(), fn_800D0864("MTM_CANCEL"));
}
}
