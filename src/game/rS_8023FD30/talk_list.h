#ifndef RS_8023FD30_TALK_LIST_H
#define RS_8023FD30_TALK_LIST_H
/* The list of conversations of the base ("whom do you want to talk to"), one original file at 0x802402B0-0x802419AC:
   its string literals and the two classes whose tables this file has. Only the files of that link unit include it.

   Compiler names, for the .symbols.json of the files that build these objects: __vt__8ConvItem = lbl_80390F30 and
   __vt__7Strip40 = lbl_80390F54. The classes are here, not in those files, because in a merged link unit every file has
   a namespace of its own, which would be part of the name. The tables are defined in fn_802414C4.cpp. Class and member
   names are guesses. */
#include "game/rS_8023FD30/types.h"
#include "game/rI_801DD7D4/hb_widget.h"
#include "game/rI_801DD7D4/vobj.h"

/* The literals are one object in .rodata, lbl_80372780. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
   its original offset in every file that includes this header. The last three belong to inline functions of
   std::string, whose code the original link took from another object. */
extern "C" void TalkListStrPool(const char** p) {
    p[0] = "MESS_CONVERS_CONTENT";                /* 0x00 heading of the names */
    p[1] = "MESS_CONVERS_IMPORTANCE";             /* 0x15 heading of the last column */
    p[2] = "CONV_INFO_DATA_";                     /* 0x2D info record of a conversation: CONV_INFO_DATA_<chapter>_<name> */
    p[3] = "_";                                   /* 0x3D */
    p[4] = "MH_INFO_SELUNIT";                     /* 0x3F help window */
    p[5] = "MESS_CONVERS_YELL";                   /* 0x4F last column: support */
    p[6] = "MESS_CONVERS_STAR1";                  /* 0x61 one to three stars */
    p[7] = "MESS_CONVERS_STAR2";                  /* 0x74 */
    p[8] = "MESS_CONVERS_STAR3";                  /* 0x87 */
    p[9] = "SFX_SYS_CURSOR_WINDOW_MOVE1";         /* 0x9A */
    p[10] = "basic_string::reserve length_error"; /* 0xB6 */
    p[11] = "basic_string: out_of_range";         /* 0xD9 */
    p[12] = "basic_string: length_error";         /* 0xF4 */
}
#endif

/* A row of the list, slots by vtable offset. kind 0 is a support conversation, kind 1 one of the base. */
class TalkItem {
public:
    virtual ~TalkItem();
    virtual const char* name(); /* message id */
    virtual int v10();
    virtual int v14();
    virtual int v18(); /* importance, one to three stars */
    virtual int v1C(); /* its condition holds (fn_800A08F0) */
    virtual int v20(); /* it has taken place: its event flag is set (fn_800A07B8) */
    int kind;
    TalkItem(int k) : kind(k) {}
};
class ConvItem : public TalkItem {
public:
    virtual ~ConvItem();
    int index; /* in the talk table of the base */
    void* info;
    ConvItem(int i, void* p) : TalkItem(1), index(i), info(p) {}
};

/* The strip with the headings above the list (0x40 bytes, no fields of its own). */
class Strip40 : public HbWidget {
public:
    virtual void v0();
    Strip40(s16 z) : HbWidget(0x1a, -0xf, 0x170, 0x18, z - 5, 0x10) { ((VO0N*)this)->v2C(); }
};

#endif
