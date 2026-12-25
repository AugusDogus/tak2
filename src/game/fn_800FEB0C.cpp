#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* gSurfaces;
extern char lbl_8034B93C[];              // surface name
extern S32 lbl_803C5D3C[], lbl_803C5DEC[], lbl_803C5DBC[], kClass_Simple[];   // class ids / masks
int fn_8012A23C(char*);                  // riding a carrier
S32 CSurfaceTable_FindType(void*, const char*, int);
}
struct Player {
    char pad0[0x32c]; S32 mode; char pad330[0x40c - 0x330];
    GP(char) movers[5];      // +0x40c, by mode
    char* Current() { return movers[mode]; }
};
static inline bool Is(char* o, S32* cls) { return (F(S32, o, 0) & cls[1]) == cls[0]; }
// Whether the camera (c) should ignore a hit of its line-of-sight test: hits on the surface type named
// lbl_8034B93C (id cached in +0xb8), on objects of three pass-through classes, on disabled objects, on class
// kClass_Simple objects of the listed types, or (other objects) while the camera's player rides a carrier.
extern "C" int fn_800FEB0C(char* c, char* o, char* hit)
{
    S32 k = F(S32, c, 0xb8);
    if (k != -1) {
        if ((S32)F(U8, hit, 0x22) == k) return 1;
    } else {
        F(S32, c, 0xb8) = CSurfaceTable_FindType(gSurfaces, lbl_8034B93C, -1);
    }
    if (o == 0) return 0;
    if (Is(o, lbl_803C5D3C) || Is(o, lbl_803C5DEC) || Is(o, lbl_803C5DBC)) return 1;
    if (F(U16, F(GP(char), o, 0x80), 2) & 1) return 1;
    if (Is(o, kClass_Simple)) {
        switch (F(S32, o, 0x1fc)) {
        case 0xa: case 0xf: case 0x14: case 0x22: case 0x23: case 0x25: case 0x26: case 0x27:
        case 0x2e: case 0x30: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49: case 0x4a:
        case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f: case 0x55: case 0x56: case 0x57:
        case 0x58: case 0x59: case 0x5d: case 0x68: case 0x6a: case 0x6b: case 0x6c: case 0x6f:
        case 0x74: case 0x94: case 0x95: case 0x96: case 0xde:
            return 1;
        }
    } else {
        Player* pl = F(GP(Player), c, 0x10);
        char* mover = pl->Current();
        if (pl->mode == 4 && fn_8012A23C(mover) != 0) return 1;
    }
    return 0;
}
