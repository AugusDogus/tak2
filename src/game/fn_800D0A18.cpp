// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x824=0,a1+0x924=0x3e01 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=2,a1+0x924=0x3e02 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=3,a1+0x924=0x3e04 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=0xffffffff,a1+0x924=0x3e03 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=1,a1+0x924=0x3e05 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=1,a1+0x924=7 PPC_RET=fn_8009C264=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x824=1,a1+0x924=7
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x824=1,a1+0x924=7
#include "port/types.h"
#include "math/vec.h"
struct Flags {
    U32 v;
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
};
struct Debris {
    char p0[0x1c];
    Flags collide;          // 0x1c
    char p20[0x64 - 0x20];
    Vec3f vel;              // 0x64
    char p70[0x5d0 - 0x70];
    F32 scale;              // 0x5d0
    void SetVel(const Vec3f& v) { vel = v; }
};
struct Creature {
    char p0[0x34];
    Vec3f pos;              // 0x34
    char p40[0x408 - 0x40];
    S32 owner;              // 0x408
    char p40c[0x824 - 0x40c];
    S32 kind;               // 0x824
    char p828[0x90c - 0x828];
    Vec3f hitPos;           // 0x90c
    char p918[0x924 - 0x918];
    U32 hitDir;             // 0x924
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern Flags lbl_80405BF8, lbl_80405C0C;   // collision flag bits
void fn_8009C0C4(Debris*, float);
Debris* fn_8009C264(int kind, void* arg, int owner);     // spawn a debris piece
float fn_801CDFCC(S32* seed, float lo, float hi);
Mtx33* fn_8020D210(Mtx33*, const Vec3f&, int, int, int);   // look-along matrix
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Throws n debris pieces from a struck enemy (o): kind 0x14 for body types 0..2 (o+0x824), else 0x13. Each piece gets
// a random velocity in the frame looking along (position - hit origin o+0x90c), spread by the hit direction
// (o+0x924: 0x3e01 right, 0x3e02 left, 0x3e04 forward and high, otherwise forward), a random spin and the two
// collision bits lbl_80405BF8 | lbl_80405C0C.
extern "C" void fn_800D0A18(Creature* o, int n, void* arg)
{
    PORT_TEMP0(Vec3f, d);
    PORT_TEMP0(Mtx33, M);
    d = o->Pos() - o->hitPos;
    fn_8020D210(&M, d, 2, 1, 1);
    int kind = 0x13;
    switch (o->kind) { case 0: case 1: case 2: kind = 0x14; break; }
    for (int i = 0; i < n; i++) {
        Vec3f v;
        Zero(v);
        switch (o->hitDir) {
        case 0x3e01:
            v.x = fn_801CDFCC(&lbl_80405F88, 2.5f, 1.5f);
            v.z = fn_801CDFCC(&lbl_80405F88, 1.5f, 0.5f);
            SetY(v, 4.0f);
            break;
        case 0x3e02:
            v.x = fn_801CDFCC(&lbl_80405F88, -2.5f, -1.5f);
            v.z = fn_801CDFCC(&lbl_80405F88, 1.5f, 0.5f);
            SetY(v, 4.0f);
            break;
        case 0x3e04:
            v.x = fn_801CDFCC(&lbl_80405F88, -0.75f, 0.75f);
            v.z = fn_801CDFCC(&lbl_80405F88, 3.5f, 2.0f);
            SetY(v, 7.0f);
            break;
        default:
            v.x = fn_801CDFCC(&lbl_80405F88, -0.75f, 0.75f);
            v.z = fn_801CDFCC(&lbl_80405F88, 3.5f, 2.0f);
            SetY(v, 3.0f);
            break;
        }
        v = v * M;
        Debris* c = fn_8009C264(kind, arg, o->owner);
        if (c) {
            c->SetVel(v);
            c->scale = 1.0f;
            fn_8009C0C4(c, fn_801CDFCC(&lbl_80405F88, 3.0f, 4.0f));
            c->collide = lbl_80405BF8 | lbl_80405C0C;
        }
    }
}
