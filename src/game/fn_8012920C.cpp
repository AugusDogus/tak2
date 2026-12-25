// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_VFORCE=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_VFORCE=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M4 {
    F32 m[16];
    M4() {}
    M4(const Mtx33& r, const Vec3f& t) {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[12] = t.x; m[13] = t.y; m[14] = t.z; m[15] = 1.0f;
    }
};
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
struct Mount { char p0[0x20]; GP(Mtx33) rot; GP(Vec3f) pos; };
struct Probe { char pad[4]; VS1(a) virtual void Get(GP(Mount)* out); };
struct Player { char p0[0x34]; Vec3f pos; char p40[0x3dc - 0x40]; GP(Probe) mount; };
struct State { GP(Player) pl; char p4[0xf4]; Vec3f local; };
// Pins the player to its mount: the mount probe gives the attachment; the local offset taken through its frame
// (as a 4x4 matrix) becomes the player's position.
extern "C" void fn_8012920C(State* s)
{
    PORT_TEMP0(GP(Mount), node);
    node = 0;
    s->pl->mount->Get(&node);
    if (node) {
        M4 m(*node->rot, *node->pos);
        s->pl->pos = s->local * m;
    }
}
