#ifndef RH_CAMPAD_H
#define RH_CAMPAD_H
/* Pad input object (lbl_804CB5B8), read by the map cameras (mapcam.h) and the map cursor (names guessed). */
#include "game/rH_80112B48/types.h"
class Pad {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C();
    virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(); virtual int v64();
    virtual int v68(); virtual int v6C(); virtual int v70(); virtual int v74(); virtual int v78(); virtual int v7C();
};
extern "C" {
extern Pad* lbl_804CB5B8;
}
#endif
