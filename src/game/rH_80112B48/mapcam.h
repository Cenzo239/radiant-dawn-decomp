#ifndef RH_MAPCAM_H
#define RH_MAPCAM_H
/* The map cameras of 0x8012F070..0x80131AEC (names guessed): the view they drive, their classes and the variables of the
   original file, which keep their symbols.txt names.

   The methods of the three camera classes are fn_ functions behind the static initialiser fn_8013157C, where the compiler
   writes the inline virtuals of a file. They are declared without a body here: fn_8013157C constructs the cameras and so
   makes the vtables, and fn_8013157C.symbols.json ties the method names to the functions. The parts of their bodies that
   own data are plain inline methods: strings are separate, writable objects only inside a class, and the tables and
   strings lie in the order of the classes and methods. */
#include "game/rH_80112B48/types.h"
#pragma pool_strings on
#pragma readonly_strings on

extern "C" void fn_80253EE4(const char*, f32); /* play a sound */

struct MapView {
    u16 flags;
    u8 pad[0xd2];
    Vec d4; Vec e0; Vec ec; Vec f8;
    f32 v104; f32 v108; f32 v10c;
};

struct MapCamBase {
    MapView* view;   /* 0x00 */
    Vec a;           /* 0x04: angles and distance to reach */
    Vec b;           /* 0x10: angles and distance now */
    int mode;        /* 0x1C: zoom step, 0..3 */
    Vec mn;          /* 0x20: the part of the map in view (fn_8012F070) */
    Vec mx;          /* 0x2C */
    Vec cur;         /* 0x38 */
    Vec tgt;         /* 0x44 */
    Vec v50;         /* 0x50 */
    Vec col;         /* 0x5C */
    f32 v68;         /* 0x68 */
};

/* the corners of the screen, as fn_80011C60 takes them */
struct ScreenCorners {
    f32 v[4][3];
};
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const ScreenCorners lbl_80369260;
#else
const ScreenCorners lbl_80369260 = {{{-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}}};
#endif
}

class MapCam : public MapCamBase {   /* vtable pointer at 0x6C */
public:
    virtual void setOffset(Vec* v);          /* 0x08 fn_8012F610 */
    virtual void clearOffset();              /* 0x0C fn_8012F62C */
    virtual const char* name() = 0;          /* 0x10 for debugging */
    virtual void control() = 0;              /* 0x14 turn and zoom with the pad */
    virtual f32 distance(int zoom) = 0;      /* 0x18 */
    virtual void follow();                   /* 0x1C fn_8012F640: a step toward the target */
};

/* the player's camera on the map: turns in steps of 45 degrees */
class GameCam : public MapCam {
public:
    virtual inline const char* name();       /* fn_80131AE0 */
    virtual inline void control();           /* fn_80131828 */
    virtual inline f32 distance(int zoom);   /* fn_801317EC */

    const char* title() { return "\x20\x83\x51\x81\x5B\x83\x80\x83\x4A\x83\x81\x83\x89"; } /* "game camera" */
    void turn(u32 pad) {
        if ((pad & 0x1000000) && a.x < 45.0f) {
            a.x += 45.0f;
            fn_80253EE4("SFX_SYS_CAMERA_ROTATE1", 0.0f);
        }
        if ((pad & 0x2000000) && a.x > -45.0f) {
            a.x -= 45.0f;
            fn_80253EE4("SFX_SYS_CAMERA_ROTATE1", 0.0f);
        }
    }
    f32 zoomDistance(int zoom) {
        f32 t[4] = {16.0f, 21.0f, 26.0f, 21.0f};
        return t[zoom];
    }
};

/* a second one that turns freely */
class TodayCam : public MapCam {
public:
    u32 v70;
    virtual inline const char* name();       /* fn_801317E0 */
    virtual inline void control();           /* fn_80131628 */
    virtual inline f32 distance(int zoom);   /* fn_801315EC */

    const char* title() { return "\x20\x96\x7B\x93\xFA\x82\xCC\x83\x4A\x83\x81\x83\x89"; } /* "today's camera" */
    f32 zoomDistance(int zoom) {
        f32 t[4] = {21.0f, 16.0f, 21.0f, 26.0f};
        return t[zoom];
    }
};

/* the camera of the scripts: no pad, no delay */
class EventCam : public MapCam {
public:
    u32 v70;
    virtual inline const char* name();       /* fn_801315E0 */
    virtual inline void control();           /* fn_801315DC */
    virtual inline void follow();            /* fn_801315C0 */
    virtual inline f32 distance(int zoom);   /* fn_801315B8 */

    const char* title() { return "\x20\x83\x43\x83\x78\x83\x93\x83\x67\x83\x4A\x83\x81\x83\x89"; } /* "event camera" */
};

/* The camera objects as plain storage: fn_8013157C, the compiler's __sinit in the original, is a
   function of ours and calls the constructors itself. */
struct MapCamObj {
    u8 b[0x6c];
    void* vt;        /* 0x6C */
};
struct MapCamObj2 {
    u8 b[0x6c];
    void* vt;        /* 0x6C */
    u8 b70[4];       /* 0x70 */
};
static MapCamObj sMapCam0;    /* lbl_804133B8: a GameCam */
static MapCamObj2 sMapCam1;   /* +0x70: a TodayCam */
static MapCamObj2 sMapCam2;   /* +0xE4 = lbl_8041349C: an EventCam */

extern "C" {
#if TARGET_PC
extern u8 lbl_804CA718;
extern f32 lbl_804CA71C;
extern u8 lbl_804CB818;
extern u8 lbl_804CB819;
extern MapCam* lbl_804CB81C;
extern u8 lbl_804CB820;
#else
u8 lbl_804CA718 = 0xff;       /* saved value of lbl_804CB818, 0xff: none (fn_8012FC90, fn_8012FC9C) */
f32 lbl_804CA71C = 4.0f;      /* how far the view may lean toward the edge of the map (fn_8012F1F4) */

u8 lbl_804CB818;              /* locks on the pad control of the camera */
u8 lbl_804CB819;              /* how fast the cursor moves: 0, 1, 2 (set by fn_80131DE4) */
MapCam* lbl_804CB81C;         /* the camera in use */
u8 lbl_804CB820;              /* its number: 0 sMapCam0, 3 sMapCam2 */
#endif
}

#endif
