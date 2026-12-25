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
extern BoxCorner kBoxCorners[8];
extern BoxEdge kBoxEdges[12];
}
#define kBoxCorners kBoxCorners
#define kBoxEdges kBoxEdges

#endif
