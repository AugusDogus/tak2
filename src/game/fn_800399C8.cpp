#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Mtx44 { F32 m[4][4]; };
extern "C" {
extern F32 lbl_8034BBE0[];      // 0.0
extern F32 lbl_8034BBE4[];      // 1.0
Mtx44* fn_80038754(char*);              // rotation matrix of the command
void fn_8000FBA0(Mtx44*, const Mtx44*); // copy matrix
}
static inline void Copy(Mtx44* d, const Mtx44* s) {
    d->m[0][0] = s->m[0][0]; d->m[0][1] = s->m[0][1]; d->m[0][2] = s->m[0][2]; d->m[0][3] = s->m[0][3];
    d->m[1][0] = s->m[1][0]; d->m[1][1] = s->m[1][1]; d->m[1][2] = s->m[1][2]; d->m[1][3] = s->m[1][3];
    d->m[2][0] = s->m[2][0]; d->m[2][1] = s->m[2][1]; d->m[2][2] = s->m[2][2]; d->m[2][3] = s->m[2][3];
    d->m[3][0] = s->m[3][0]; d->m[3][1] = s->m[3][1]; d->m[3][2] = s->m[3][2]; d->m[3][3] = s->m[3][3];
}
// o = a * b for affine matrices (last column 0, 0, 0, 1).
static inline void Mul(Mtx44* o, const Mtx44* a, const Mtx44* b) {
    for (int i = 0; i < 4; i++) {
        o->m[i][0] = a->m[i][0] * b->m[0][0] + a->m[i][1] * b->m[1][0] + a->m[i][2] * b->m[2][0];
        o->m[i][1] = a->m[i][0] * b->m[0][1] + a->m[i][1] * b->m[1][1] + a->m[i][2] * b->m[2][1];
        o->m[i][2] = a->m[i][0] * b->m[0][2] + a->m[i][1] * b->m[1][2] + a->m[i][2] * b->m[2][2];
    }
    o->m[3][0] += b->m[3][0];
    o->m[3][1] += b->m[3][1];
    o->m[3][2] += b->m[3][2];
    o->m[0][3] = lbl_8034BBE0[0];
    o->m[1][3] = lbl_8034BBE0[0];
    o->m[2][3] = lbl_8034BBE0[0];
    o->m[3][3] = lbl_8034BBE4[0];
}

// Build the command's world matrix (+0xd4): scale * (rotation + position), then the parent's
// matrix, then the definition's base matrix.
extern "C" void fn_800399C8(char* p) {
    Mtx44 a, b;
    Mtx44* m = &F(Mtx44, p, 0xd4);
    Copy(m, fn_80038754(p));
    m->m[3][0] = F(Vec3f, p, 0x68).x;
    m->m[3][1] = F(Vec3f, p, 0x68).y;
    m->m[3][2] = F(Vec3f, p, 0x68).z;
    float zero = lbl_8034BBE0[0];
    a.m[0][0] = F(Vec3f, p, 0x84).x; a.m[0][1] = zero; a.m[0][2] = zero; a.m[0][3] = zero;
    a.m[1][0] = zero; a.m[1][1] = F(Vec3f, p, 0x84).y; a.m[1][2] = zero; a.m[1][3] = zero;
    a.m[2][0] = zero; a.m[2][1] = zero; a.m[2][2] = F(Vec3f, p, 0x84).z; a.m[2][3] = zero;
    a.m[3][0] = zero; a.m[3][1] = zero; a.m[3][2] = zero; a.m[3][3] = lbl_8034BBE4[0];
    Mul(&b, &a, m);
    fn_8000FBA0(m, &b);
    char* parent = F(char*, p, 0x14);
    if (parent) {
        Mul(&a, m, &F(Mtx44, parent, 0xd4));
        fn_8000FBA0(m, &a);
    }
    Mul(&a, m, &F(Mtx44, F(char*, p, 0x8), 0xbc));
    fn_8000FBA0(m, &a);
}
