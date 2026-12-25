#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x803D6EB8=0x91500000,0x91500000=0x00000200,0x91500084=0x91501000,0x91501000=0x00010200,0x91501084=0x91502000,0x91502000=0x00020200,0x91502084=0x91503000,0x91503000=0x00030200,0x91503084=0x91504000,0x91504000=0x00040200,0x91504084=0x91505000,0x91505000=0x00050200,0x91505084=0x91506000,0x91506000=0x00060200,0x91506084=0x91507000,0x91507000=0x00070200,0x91507084=0x91508000,0x91508000=0x00080200,0x91508084=0x00000000
// ppcdiff-run: PPC_POKE=0x803D6EB8=0x91500000,0x91500000=0x00000240,0x91500084=0x91501000,0x91501000=0x00010240,0x91501084=0x91502000,0x91502000=0x00020240,0x91502084=0x91503000,0x91503000=0x00030240,0x91503084=0x91504000,0x91504000=0x00040240,0x91504084=0x91505000,0x91505000=0x00050240,0x91505084=0x91506000,0x91506000=0x00060240,0x91506084=0x91507000,0x91507000=0x00070240,0x91507084=0x91508000,0x91508000=0x00080240,0x91508084=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0 PPC_POKE=0x803D6EB8=0x91500000,0x91500000=0x00000200,0x91500084=0x91501000,0x91501000=0x00010200,0x91501084=0x91502000,0x91502000=0x00020200,0x91502084=0x91503000,0x91503000=0x00030200,0x91503084=0x91504000,0x91504000=0x00040200,0x91504084=0x91505000,0x91505000=0x00050200,0x91505084=0x91506000,0x91506000=0x00060200,0x91506084=0x91507000,0x91507000=0x00070200,0x91507084=0x91508000,0x91508000=0x00080200,0x91508084=0x00000000
struct M4;
extern "C" int fn_8000FBA0(M4*, const M4*);
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f SetRotated(const Vec3f& v, const M4& M);
    Vec3f Get() const { return Vec3f(x, y, z); }
};
struct M4 {
    F32 m[4][4];
    M4() {}
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
};
static inline Vec3f Point(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
inline Vec3f Vec3f::SetRotated(const Vec3f& v, const M4& M)
{
    x = v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0];
    y = v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1];
    z = v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2];
    return *this;
}
struct Pose { char pad[0xc]; M4 m; };
struct Light { U8 pad0; U8 type; U16 flags; char pad4[0x80]; GP(Light) next; };
struct Light0 { char pad[0xc]; Vec3f local, pos; char pad24[0x18]; Vec3f localDir, dir; char pad54[4]; U8 fixedDir; };
struct Light3 { char pad[0xc]; Vec3f local; char pad18[0x24]; Vec3f localDir, pos, dir; };
struct Light5 { char pad[0xc]; GP(Vec3f) local; char pad10[0xc]; Vec3f pos; };
struct Light8 { char pad[0xc]; Vec3f local, pos; char pad24[0x30]; GP(Pose) localPose; GP(Pose) pose; };
struct LightList { GP(Light) head; S32 pad4[3]; };
extern "C" {
extern LightList lbl_803D6EB8;
}
// Moves every active light by the frame, or copies its local placement when it has none.
extern "C" void fn_80289F10(const M4* M, const M4* pose)
{
    Light* n = lbl_803D6EB8.head;
    while (n) {
        Light* cur = n;
        n = n->next;
        unsigned flags = cur->flags;
        if (!(flags & 0x200)) continue;
        switch (cur->type) {
        case 0: {
            Light0* l = (Light0*)cur;
            if (!M || (flags & 0x40)) {
                l->pos = l->local;
                l->dir = l->localDir;
            } else {
                l->pos = Point(l->local.Get(), *M);
                if (l->fixedDir & 1)
                    l->dir = l->localDir;
                else
                    l->dir.Get().SetRotated(l->localDir.Get(), *M);
            }
            break;
        }
        case 1: {
            Light0* l = (Light0*)cur;
            if (!M || (flags & 0x40))
                l->pos = l->local;
            else
                l->pos.Get().SetRotated(l->local.Get(), *M);
            break;
        }
        case 2:
        case 6: {
            Light0* l = (Light0*)cur;
            if (!M || (flags & 0x40))
                l->pos = l->local;
            else
                l->pos = Point(l->local.Get(), *M);
            break;
        }
        case 3: {
            Light3* l = (Light3*)cur;
            if (!M || (flags & 0x40)) {
                l->pos = l->local;
                l->dir = l->localDir;
            } else {
                l->pos = Point(l->local.Get(), *M);
                l->dir.Get().SetRotated(l->localDir.Get(), *M);
            }
            break;
        }
        case 4:
            break;
        case 5: {
            Light5* l = (Light5*)cur;
            if (!M || (flags & 0x40))
                l->pos = *l->local;
            else
                l->pos = Point(*l->local, *M);
            break;
        }
        case 7: {
            Light0* l = (Light0*)cur;
            if (!M || (flags & 0x40))
                l->pos = l->local;
            else
                l->pos = Point(l->local.Get(), *M);
            break;
        }
        case 8: {
            Light8* l = (Light8*)cur;
            if (!M || (flags & 0x40)) {
                l->pos = l->local;
                l->pose->m = l->localPose->m;
            } else {
                l->pos = Point(l->local.Get(), *M);
                l->pose->m.Mul(l->localPose->m, *pose);
            }
            break;
        }
        }
    }
}
