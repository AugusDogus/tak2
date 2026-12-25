#include "port/types.h"
// ppcdiff: vfill=1 vstk=1
// ppcdiff-run: --sane PPC_RET=fn_8020EA44=1
// ppcdiff-run: --sane PPC_RET=fn_8020EA44=0
// ppcdiff-run: --sane PPC_RET=fn_8020EA44=1 PPC_FEWVALS=3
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
    M4& operator=(const M4& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        m[12] = o.m[12]; m[13] = o.m[13]; m[14] = o.m[14]; m[15] = o.m[15];
        return *this;
    }
    void Invert();
};
extern "C" int fn_8020EA44(M4* m, M4* inv);       // in a1=16 out a2=16   4x4 inverse
inline void M4::Invert() { PORT_TEMP0(M4, inv); if (fn_8020EA44(this, &inv)) *this = inv; }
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
// Record the player's position in the local frame of the object reported by its +0x3dc probe (rotation +0x20,
// translation +0x24): the frame is built as a 4x4 matrix, inverted when possible, and the player position taken
// through it into s+0xf8.
extern "C" void fn_80128FF4(State* s)
{
    PORT_TEMP0(GP(Mount), node);
    node = 0;
    s->pl->mount->Get(&node);
    PORT_TEMP(M4, m)(*node->rot, *node->pos);
    m.Invert();
    s->local = s->pl->pos * m;
}
