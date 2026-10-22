#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a2+0x954=1
// ppcdiff-run: --sane PPC_POKE=a2+0x954=0 PPC_ARGS=a3=0
// ppcdiff-run: --sane PPC_POKE=a2+0x954=0 PPC_ARGS=a3=1
// ppcdiff-run: --sane PPC_POKE=a2+0x954=1 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a2+0x954=0 PPC_ARGS=a3=0 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
Vec3f fn_801711D0(char* p);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
}
// World velocity of the ride (s; *s = player with its matrix at +0x40) from its local velocity +0xbec
// (side, up, forward): while airborne (+0x954) the forward part runs along the track direction (fn_801711D0);
// otherwise along the player's forward axis, with the boost +0x9e0 * +0xa38 added unless `plain`. The up part is
// added to y as is.
extern "C" Vec3f* fn_80171310(Vec3f* out, char* s, int plain)
{
    float vx = F(F32, s, 0xbec), vy = F(F32, s, 0xbf0), vz = F(F32, s, 0xbf4);
    float rx, ry, rz;
    if (F(S32, s, 0x954) != 0) {
        F32* m = (F32*)(F(GP(char), s, 0) + 0x40);
        float wx = vx * m[0], wz = vx * m[2], wy = vx * m[1];
        wy = wy + vy;
        PORT_TEMP0(Vec3f, dir);
        dir = fn_801711D0(s);
        rx = wx + dir.x * vz;
        ry = wy + dir.y * vz;
        rz = wz + dir.z * vz;
    } else {
        float z = vz;
        if (plain == 0) z = F(F32, s, 0x9e0) * F(F32, s, 0xa38) + vz;
        F32* m = (F32*)(F(GP(char), s, 0) + 0x40);
        rx = vx * m[0] + z * m[6];
        ry = vx * m[1] + z * m[7];
        rz = vx * m[2] + z * m[8];
        ry = ry + vy;
    }
    out->x = rx;
    out->y = ry;
    out->z = rz;
    return out;
}
