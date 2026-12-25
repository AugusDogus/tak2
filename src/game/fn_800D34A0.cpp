#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1
#include "math/vec.h"
struct NodeXform {
    F32 m[16];
    Vec3f Pos() const { return Vec3f(m[8], m[9], m[10]); }
};
struct Node {
    char p0[0x40];
    NodeXform mtx;              // 0x40
};
struct Creature {
    char p0[0x34];
    Vec3f pos;              // 0x34
    char p40[0x408 - 0x40];
    S32 owner;              // 0x408
    char p40c[0x824 - 0x40c];
    S32 kind;               // 0x824
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern S32 lbl_80405F88;                // RNG
char* fn_80099AD4(void*, int, Vec3f, int);      // spawn debris object
void* fn_801BB8D8(int);                  // new
float fn_801CDFCC(S32* seed, float lo, float hi);
Node* fn_8023B9F8(Creature*, const char*);   // find node
extern char lbl_80354E30[], lbl_8035BB18[];     // node names
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Scatter nine debris objects (kind 0xd) around a creature's node (named by mode +0x824): a 3x3 grid two units
// apart with a common random shift of +-3 and a per-object jitter of +-1 (height -0.25..0.75), relative to the
// node's local position plus the creature's position.
extern "C" void fn_800D34A0(Creature* s)
{
    Vec3f base;
    if (s->kind == 4) base = fn_8023B9F8(s, lbl_80354E30)->mtx.Pos();
    else base = fn_8023B9F8(s, lbl_8035BB18)->mtx.Pos();
    float ox = fn_801CDFCC(&lbl_80405F88, -3.0f, 3.0f);
    float oz = fn_801CDFCC(&lbl_80405F88, -3.0f, 3.0f);
    for (int i = -3; i <= 2; i += 2) {
        for (int j = -3; j <= 2; j += 2) {
            Vec3f v;
            Zero(v);
            v.x = fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f) + (float)i + ox;
            v.y = fn_801CDFCC(&lbl_80405F88, -0.25f, 0.75f);
            v.z = fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f) + (float)j + oz;
            v = v + base;
            v = v + s->Pos();
            fn_80099AD4(fn_801BB8D8(0x648), 0xd, v, s->owner);
        }
    }
}
