#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;             // spawn point table (0xe0-byte entries)
extern const F32 lbl_8034BBD4[];
int fn_80214620(void*, int);
}
struct Rot33 { F32 m[9]; };
static inline void Copy(Rot33* d, const Rot33* s) {
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[8] = s->m[8];
}

static inline void Blend(char* p, int id) {
    char* e = (char*)(F(int, F(char*, p, 0x8), 0x64) * 0xe0);
    e += (int)lbl_8040572C;
    if (fn_80214620(e + 0x70, id)) {
        F(float, e, 0x8c) = lbl_8034BBD4[0];
        if (F(int, e, 0x84)) {
            F(float, e, 0x8c) = F(float, e, 0x88);
            F(Vec3f, e, 0x94) = F(Vec3f, e, 0x40);
            Copy(&F(Rot33, e, 0xa0), &F(Rot33, e, 0x4c));
        }
    }
}

// Set the blend mode (1 or 2) in flags bits 0-1; if the spawn point has the matching sub-id,
// reset its blend timer and (when blending) remember the current placement.
extern "C" void fn_80039578(char* p, int mode) {
    switch (mode) {
    case 2:
        Blend(p, 4);
        break;
    case 1:
        Blend(p, 0xb);
        break;
    }
    F(unsigned, p, 0x130) = (F(unsigned, p, 0x130) & ~3) | mode;
}
