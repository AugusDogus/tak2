#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
extern F32 lbl_803D5278[];  // frame time
float fn_8018D424(float);     // sinf

extern F32 lbl_80406F6C;    // 2 pi
extern float lbl_80347424[], lbl_80347428[], lbl_8034742C[];
}

// Script (x, y, z, -, phase): figure-eight hover of the caller around (x, y, z) in its own
// frame; advances the phase by 2*dt and pushes (1, phase).
extern "C" void fn_8002BDD8(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    Vec3f c;
    Vec3f* pc = &c;
    Vec3f* sp = &F(Vec3f, self, 0x34);
    c.x = fn_802AB6B8(a, b);
    pc->y = fn_802AB6B8(a, b);
    pc->z = fn_802AB6B8(a, b);
    fn_802AB650(a, b);
    float ph = fn_802AB6B8(a, b) + (lbl_803D5278[0] + lbl_803D5278[0]);
    Vec3f d = c - *sp;
    if (ph > lbl_80406F6C) ph -= lbl_80406F6C;
    Vec3f off(lbl_80347424[0], lbl_80347424[0], lbl_80347424[0]);
    off.x = fn_8018D424(ph) * lbl_80347428[0];
    off.y = fn_8018D424(ph + ph) * lbl_8034742C[0];
    off = off * F(Mtx33, self, 0x40);
    off = off + c;
    *sp = off;
    fn_802AB564(a, b, 1);
    fn_802AB5A4(a, b, ph);
}
