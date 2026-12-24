/* fn_80242850 creates the process "BaseConversationProc" (0x48 bytes), the conversations of the base. Its script and its
   class table are here too. The script stays out of the files with string literals: a file whose macros name functions is
   merged into its link unit after preprocessing, and the string pool of talk_proc.h would come along. */
#include "game/rS_8023FD30/types.h"
#include "game/rK_800CF8BC/procscript.h"

struct TalkProc {
    u8 pad00[0x40];
    void* vt;
    u32 v44;
};

extern "C" {
TalkProc* fn_80081194(void* script, void* parent);
void fn_801E4094(TalkProc* p); /* constructor of the base class */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80390F88[];
extern void* lbl_803910B8[];
#else
BOOL fn_80058718(void);
BOOL fn_8002460C(void);
void fn_801E58A0(void);
void fn_80241BE8(void);
void fn_80241BEC(void);
void fn_80241BF0(void);
void fn_80241ED0(void);
void fn_80241EE4(void);
void fn_80241F3C(void);
void fn_802420CC(void);
void fn_8024212C(void);
void fn_80242430(void);
void fn_80242514(void);
void fn_8024253C(void);
void fn_80242664(void);

/* Commands that procscript.h does not have */
#define PS_CALL_UNTIL(f) PS_CMD(0x201A, 0), (void*)(f)        /* called every frame until fn_80083B78 */
#define PS_UNBLOCK PS_CMD(0x1023, 0)                          /* stops blocking the parent process */
#define PS_FADE_ASYNC(mode, ms) PS_CMD(0x2103, mode), (void*)(ms) /* screen fade; the script goes on */
#define PS_WAIT_FADE PS_CMD(0x1104, 0)

/* fn_80058718 and fn_8002460C are true in the two special modes, which fade in another way. */
#pragma push
#pragma readonly_strings on
#pragma pool_strings off /* the name is an object of its own (lbl_80372890) */
void* lbl_80390F88[] = {
    PS_NAME("BaseConversationProc"),
    PS_ON_END(fn_80241ED0),
    PS_YIELD,
    PS_CALL(fn_80241BEC),
    PS_CALL_UNTIL(fn_80241BE8),
    PS_ON_IDLE(fn_801E58A0),
    PS_GOTO_IF(2, fn_80058718),
    PS_GOTO_IF(2, fn_8002460C),
    PS_LABEL(1),
    PS_FADE_ASYNC(2, 300),
    PS_GOTO(0),
    PS_LABEL(2),
    PS_FADE(7, 300),
    PS_GOTO(0),

    PS_LABEL(0),
    PS_CALL(fn_80241BF0), /* title strip and help bar */
    PS_LABEL(3),
    PS_CALL(fn_80241F3C), /* the list */
    PS_LABEL(4),
    PS_CALL(fn_802420CC),
    PS_CALL_UNTIL(fn_8024212C), /* the player chooses a conversation, or leaves (label 7) */
    PS_LABEL(5),
    PS_CALL(fn_80242430), /* yes or no? */
    PS_CALL(fn_80242514), /* yes: label 6 */
    PS_GOTO(4),

    PS_LABEL(6),
    PS_FADE_ASYNC(3, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_8024253C), /* the conversation */
    PS_FADE_ASYNC(1, 0),
    PS_WAIT_FADE,
    PS_CALL(fn_80242664), /* its results */
    PS_FADE_ASYNC(2, 300),
    PS_YIELD,
    PS_GOTO(4),

    PS_LABEL(7),
    PS_WAIT_FADE,
    PS_GOTO_IF(9, fn_80058718),
    PS_GOTO_IF(9, fn_8002460C),
    PS_FADE_ASYNC(3, 300),
    PS_WAIT_FADE,
    PS_LABEL(8),
    PS_LABEL(9),
    PS_GOTO_IFNOT(10, fn_80058718),
    PS_GOTO_IFNOT(10, fn_8002460C),
    PS_FADE_ASYNC(7, 300),
    PS_UNBLOCK,
    PS_YIELD,
    PS_LABEL(10),
    PS_END,
};
#pragma pop

/* Class table of the process: only the destructor. Weak: fn_80242850 reaches it by name, not through the script. */
__declspec(weak) void* lbl_803910B8[3] = { 0, 0, (void*)fn_80241EE4 };
#endif

TalkProc* fn_80242850(void* parent) {
    TalkProc* p = fn_80081194(lbl_80390F88, parent);
    if (p) {
        fn_801E4094(p);
        p->vt = lbl_803910B8;
        p->v44 = 0;
    }
    return p;
}
}
