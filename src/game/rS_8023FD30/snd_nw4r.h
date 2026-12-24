#ifndef RS_8023FD30_SND_NW4R_H
#define RS_8023FD30_SND_NW4R_H
/* The part of nw4r's LinkList.h that the sound manager unit uses (fn_8024CF54), with its pointer check. The other
   header function with a check, of SoundArchivePlayer.h, is in snd_archive_player.h, which has to come first:
   MWCC keeps the strings of an inline function apart (`@STRING@<function>`) and puts them behind the other data of
   the file, the message before the file name and the function defined last first: the end of the unit's .data,
   lbl_80391894 .. lbl_803918F4. The literals of a plain function come out in front of them, the file name first.
   A header of its own, because the string objects carry the class name: a class of a per-function file sits in a
   namespace of the merged source. Own names, as the game code does not see the library's headers. */
#include "game/rS_8023FD30/snd_archive_player.h"

extern "C" void fn_8029C20C(const char* file, int line, const char* message, ...);   /* nw4r::db::Panic */

/* nw4r::ut::LinkListNode and LinkListImpl::Iterator */
struct SndListNode {
    SndListNode* next;
    SndListNode* prev;
};
struct SndListIter {
    SndListNode* node;
};
extern "C" void fn_802BC3D4(void* list, SndListIter it, SndListNode* node);   /* LinkListImpl::Insert */

/* nw4r::ut::LinkList<Sound3DListener, 0x50>: the listeners of the Sound3DManager */
struct SndListenerList {
    unsigned int size;
    SndListNode node;

    SndListIter GetEndIter() {
        SndListIter it;
        it.node = &node;
        return it;
    }
    static SndListNode* GetNodeFromPointer(void* p) {
        if (p == 0) {
            fn_8029C20C("LinkList.h", 0x233, "NW4R:Pointer must not be NULL (p)");
        }
        return (SndListNode*)((unsigned char*)p + 0x50);
    }
    void PushBack(void* p) {
        SndListIter it = GetEndIter();
        fn_802BC3D4(this, it, GetNodeFromPointer(p));
    }
};

#endif
