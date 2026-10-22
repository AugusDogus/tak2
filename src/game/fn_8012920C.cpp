// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_VFORCE=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_VFORCE=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
// Pins the player (owner of s) to its mount: the mount probe (+0x3dc) gives the attachment (matrix pointer +0x20,
// position pointer +0x24); the local offset +0xf8 turned by the matrix plus the position becomes the owner's
// position (+0x34). (The original also assembles a 4x4 matrix on the stack and discards it.)
extern "C" void fn_8012920C(char* s)
{
    GP(char) h = 0;
    F(GP(Probe), F(GP(char), s, 0), 0x3dc)->Get(&h);
    if (h == 0) return;
    F32* m = F(GP(F32), h, 0x20);
    F32* t = F(GP(F32), h, 0x24);
    char* own = F(GP(char), s, 0);
    float vx = F(F32, s, 0xf8), vy = F(F32, s, 0xfc), vz = F(F32, s, 0x100);
    float x = vz * m[6] + (vx * m[0] + vy * m[3]) + t[0];
    float y = vz * m[7] + (vx * m[1] + vy * m[4]) + t[1];
    float z = vz * m[8] + (vx * m[2] + vy * m[5]) + t[2];
    F(F32, own, 0x34) = x;
    F(F32, own, 0x3c) = z;
    F(F32, own, 0x38) = y;
}
