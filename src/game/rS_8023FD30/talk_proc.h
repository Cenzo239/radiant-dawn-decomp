#ifndef RS_8023FD30_TALK_PROC_H
#define RS_8023FD30_TALK_PROC_H
/* The process "BaseConversationProc", the conversations of the base (one original file, 0x80241BF0-0x802428AC): its
   string literals, one object in .rodata (lbl_803728A8). Only the files of that link unit include this header; its
   script and its class table are in fn_80241ED0.cpp. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
   its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void TalkProcStrPool(const char** p) {
    p[0] = "MESS_INFO_ASK_WHOM"; /* 0x00 title of the window: whom to talk to */
    p[1] = "";                   /* 0x13 */
    p[2] = "MESS_INFO_HELP01";   /* 0x14 help bar while the list has the cursor */
    p[3] = "MH_INFO_TALKED_NG";  /* 0x25 help window: this conversation has taken place */
    p[4] = "SFX_SYS_SELECT1";    /* 0x37 */
    p[5] = "SFX_SYS_CANCEL1";    /* 0x47 */
    p[6] = "MESS_INFO_CONFIRM";  /* 0x57 title during the question yes or no */
    p[7] = "MESS_INFO_HELP02";   /* 0x69 its help bar */
    p[8] = "RID_SALLY_BGMASK";   /* 0x7A */
}
#endif

#endif
