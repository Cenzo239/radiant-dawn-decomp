/* fn_8022860C (0x98): page of the "assign skill" screen (script lbl_8038FF24, label 0xF): asks whether to drop the skill
 * picked from the unit's list and sets the caption (0x80) and the help bar (-0x1000). The answer is read by fn_802286A4.
 * Exact; names and fields are guesses. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/assign_skill.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);            /* child widget by id */
void* fn_801E041C(const char*, const char*);   /* yes/no menu */
void* fn_800D5448(void*, void*, int);          /* opens a menu */
struct Text { u8 p[0x40]; const char* caption; u8 p44[0x20]; const char* help; };
static inline void setHelp(void* s, const char* const& str) { Text* h = (Text*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->help = str; }
void fn_8022860C(void* s) {
    u8* m = (u8*)fn_801E041C(0, 0);
    *(s16*)(m + 8) = 0x180;
    *(s16*)(m + 0xa) = 0x1b;
    m[0x24] = 1;
    fn_800D5448(m, s, 0);
    { Text* t = (Text*)fn_801E5640(s, 0x80, 0); t->caption = "MESS_EDU_SKL_DROP_CONFIRM"; }
    setHelp(s, "MESS_COMMON_HELP00");
}
}
