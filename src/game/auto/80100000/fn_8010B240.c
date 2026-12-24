#include "game/auto/m2c_prelude.h"
#include "game/rP_80105B04/u_80109B18.h"

/* A terrain by number (one byte: a cell of the map). */
TerrainData* fn_8010B240(u8 no) {
    return &lbl_804CB7B0[no];
}
