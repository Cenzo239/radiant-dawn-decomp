/* fn_80044530 starts the processes of a battle map. The process scripts of the map's main file stand here, .data
   0x80379F58-0x8037A1E8: the function reaches the first three from the section's pooled base. They stay separate objects
   (a struct would fold the offsets); fn_80044588 and fn_8009E704.. use the first and the third too.
   Command words: see lbl_803789A0 (rA_800068A0/fn_80023360.cpp) and rJ_800799AC/NOTES.md. Also used here:
     0x2012 call; the script goes on in the same frame if the function returns nonzero, else a frame later
     0x2025 end the process of that name
     0x110F wait for the callbacks that run after drawing
     0x120B next step of the game (fn_800CD4A4): the label of the GameController script (lbl_803832E0) */
#include "game/rT_80026898/types.h"
#include "game/rT_80026898/u_80042AE8.h"
#pragma use_lmw_stmw on
extern "C" {
void* fn_80081194(void*, void*);
void* fn_80081050(void*, void*);
void fn_800CD4A4(int);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The functions of the scripts; they get the process as argument */
void fn_80042AE8();
void fn_80042C84();
void fn_80042D38();
void fn_80043048(void*);
void fn_80043078(void*);
void fn_80043208();
void fn_80043214(void*);
void fn_800432A4();
void fn_8004333C();
void fn_80043418(void*);
void fn_8004357C();
void fn_8004361C();
void fn_800437D0();
void fn_80043BAC();
void fn_80043D3C();
void fn_80043D6C();
void fn_80043E50();
void fn_80044180(void*);
void fn_800441F0(void*);
void fn_8004425C();
void fn_80044284();
void fn_800443F0(void*);
void fn_8004442C(void*);
void fn_80044480(void*);
void fn_80044850();
void fn_80044914(void*);
void fn_80044A04(void*);
void fn_80044A34(void*);
void fn_80044A84();
void fn_80054194(void*);
void fn_800542D8();
void fn_80054378(void*);
void fn_80054EB4(void*);
void fn_80054EBC(void*);
void fn_80055350(void*);
void fn_800556C0(void*);
void fn_8005583C(void*);
void fn_800787E4();
void fn_8009EBC4(void*);
void fn_8009ECD8(void*);
void fn_8009EEEC(void*);
void fn_8009F1A8(void*);
void fn_800A1D40();
void fn_800F3874();
void fn_80113370();
void fn_8012DE54();
void fn_8012FCB0();
void fn_8013E77C();
void fn_801855E0(void*);
void fn_8019FEFC(void*);

/* E_BMapBGMCtrl: the music of the map */
void* lbl_80379F58[13] = {
    (void*)0x2003, (void*)lbl_80361628,
    (void*)0x2004, (void*)fn_80044284, /* the normal volumes again, unless the game is over */
    (void*)0x200F, (void*)fn_8004425C,
    (void*)0x0005100A,
    (void*)0x1001,                     /* 0: every second frame, the track that fits the situation */
    (void*)0x200F, (void*)fn_80043E50,
    (void*)0x0001100A,
    (void*)0x100C,
    0,
};

/* 0x80379F8C, E_BMapBGMWaitOpening: ends when the music of the first phase has started and ended */
static void* childScript[7] = {
    (void*)0x2003, (void*)lbl_80361638,
    (void*)0x201A, (void*)fn_80044180,
    (void*)0x201A, (void*)fn_800441F0,
    0,
};

/* E_BMapMain: the phases of a map. fn_800444F4 jumps to a label from outside: 1 when the chapter is won, 2 to save and go
   on, 3 when the game is over, 6 to leave the map. The two processes ended by name are tokens that event scripts leave
   (fn_800A2D0C, fn_800A2D3C). */
void* lbl_80379FA8[130] = {
    (void*)0x2003, (void*)lbl_80361650,
    (void*)0x54911001,                 /* a label that no goto uses */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80042AE8, /* support points and flags of the units */
    (void*)0x200F, (void*)fn_80113370,
    (void*)0x200F, (void*)fn_8012DE54,
    (void*)0x200F, (void*)fn_800432A4, /* the cursor goes to a unit of the side */

    (void*)0x1001,                     /* 0: a phase starts (lbl_803CAB38 + 0x11 is the side) */
    (void*)0x2025, (void*)lbl_8036165C,
    (void*)0x2012, (void*)fn_8009EBC4, /* events of this turn */
    (void*)0x2012, (void*)fn_8009F1A8, /* events that a flag starts */
    (void*)0x2012, (void*)fn_8009EEEC,
    (void*)0x2012, (void*)fn_800A1D40, /* goes to 3 or 1 if the flag gf_gameover or gf_complete is set */
    (void*)0x200F, (void*)fn_80043214, /* goes to 5 if the side has no unit on the map */
    (void*)0x200F, (void*)fn_8013E77C,
    (void*)0x200F, (void*)fn_8004333C,
    (void*)0x200F, (void*)fn_80043418, /* E_PhaseChange: the name of the phase */
    (void*)0x100A,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80042C84,
    (void*)0x200F, (void*)fn_8004442C, /* keeps the map camera in this process */
    (void*)0x2012, (void*)fn_80055350, /* E_Bless: skills that heal the units around */
    (void*)0x2012, (void*)fn_800556C0, /* E_RoundEquipRodCond: staves that cure their unit */
    (void*)0x2012, (void*)fn_80054EB4, /* E_RoundCond: conditions that end */
    (void*)0x2012, (void*)fn_80054194, /* E_RoundBeast: transformations */
    (void*)0x2012, (void*)fn_80054378, /* E_RoundHP: poison */
    (void*)0x2012, (void*)fn_800542D8, /* support points of units that stand side by side */
    (void*)0x2012, (void*)fn_8005583C, /* traps */
    (void*)0x200F, (void*)fn_80044480, /* the camera again */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800443F0,
    (void*)0x200F, (void*)fn_8004333C,
    (void*)0x1206,
    (void*)0x2025, (void*)lbl_80361668,
    (void*)0x2012, (void*)fn_8009ECD8, /* events of this turn, after its start */

    (void*)0x00041001,                 /* 4: the units act; a map loaded from a battle save starts here (fn_80044588) */
    (void*)0x200F, (void*)fn_80043048, /* E_BMapPlph: the player moves the side */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80043078, /* E_CP_PhaseMain: the game moves the side */
    (void*)0x100A,
    (void*)0x2012, (void*)fn_80054EBC, /* E_RoundCond again */
    (void*)0x200F, (void*)fn_80042D38, /* the units may act again */
    (void*)0x00051001,                 /* 5: the next side */
    (void*)0x200F, (void*)fn_80043208,
    (void*)0x100C,

    (void*)0x00011001,                 /* 1: the chapter is won */
    (void*)0x2025, (void*)lbl_80361628,
    (void*)0x200F, (void*)fn_801855E0,
    (void*)0x100A,
    (void*)0x0016120B,                 /* save menu, then the next chapter */
    (void*)0x200F, (void*)fn_8004357C,
    (void*)0x200F, (void*)fn_800437D0,
    (void*)0x200F, (void*)fn_8004361C,
    (void*)0x200F, (void*)fn_80043D6C,
    (void*)0x0006100C,

    (void*)0x00021001,                 /* 2: a save during the chapter */
    (void*)0x2025, (void*)lbl_80361628,
    (void*)0x200F, (void*)fn_80043BAC,
    (void*)0x200F, (void*)fn_80043D6C,
    (void*)0x0017120B,                 /* save menu, then the map again */
    (void*)0x0006100C,

    (void*)0x00031001,                 /* 3: the game is over */
    (void*)0x200F, (void*)fn_8012FCB0,
    (void*)0x0028100A,
    (void*)0x2025, (void*)lbl_80361628,
    (void*)0x200F, (void*)fn_8019FEFC, /* E_GameOver */
    (void*)0x200F, (void*)fn_80043D3C,
    (void*)0x100A,
    (void*)0x001C120B,                 /* title */

    (void*)0x00061001,                 /* 6: frees the map */
    (void*)0x200F, (void*)fn_80044914,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800F3874,
    (void*)0x200F, (void*)fn_80044850,
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_800787E4, /* closes the heaps of the files and of the map */
    (void*)0x200F, (void*)fn_800787E4,
    0,
};

/* E_BMapHeap: runs another script (+0x54, set by fn_80044AF0) in the memory of the map's files. fn_80044A34 replaces their
   heap and starts the script, fn_80044A84 opens the heap again and loads the map. */
void* lbl_8037A1B0[14] = {
    (void*)0x2003, (void*)lbl_80361678,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80044A04,
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_80044A34,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80044A84,
    (void*)0x100A,
    0,
};
#else
extern char lbl_80379F58[];
extern char lbl_80379FA8[];
#define childScript (lbl_80379F58 + 0x34)
#endif

void fn_80044530(void* parent) {
    fn_80081194(childScript, fn_80081050(lbl_80379F58, fn_80081194(lbl_80379FA8, parent)));
    fn_800CD4A4(0x13);
}
}
