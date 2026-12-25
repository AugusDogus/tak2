#ifndef GAME_BOX_H
#define GAME_BOX_H
// The corners and edges of a box as tables of indices.
#include "port/types.h"
#include "game/check.h"

// Corner of a box: which of the six floats of an Aabb are its x, y and z.
struct BoxCorner {
    S32 x, y, z;
};
SIZE_CHECK(BoxCorner, 0xC);

// Two corners that an edge joins.
struct BoxEdge {
    S32 a, b;
};
SIZE_CHECK(BoxEdge, 0x8);

extern "C" {
extern BoxCorner lbl_803A80A4[8];
extern BoxEdge lbl_803A8104[12];
}
#define kBoxCorners lbl_803A80A4
#define kBoxEdges lbl_803A8104

#endif
