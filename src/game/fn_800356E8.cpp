#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_8034BAC0[];           // 1.0
extern F32 lbl_8034BAC4[];           // 0.0
int fn_80038374(char*, int, int, int); // read next token of the given kind
void fn_8028E98C(F32*);
void* ParticleEmitter_Create(char*, Vec3f*, int, int, int, int, int, int, int);
int Emitter__Deactivate(void*);
int fn_80038620(char*);
int fn_80038530(char*);
}

// Command type 5: named effect at the position (identity transform), then finish.
extern "C" int fn_800356E8(char* p) {
    if (!fn_80038374(p, 0xd, -1, -1)) return 0;
    F32* m = &F(float, p, 0xd4);
    float one = lbl_8034BAC0[0];
    m[0] = one;
    float zero = lbl_8034BAC4[0];
    m[1] = zero;
    m[2] = zero;
    m[3] = zero;
    m[4] = zero;
    m[5] = one;
    m[6] = zero;
    m[7] = zero;
    m[8] = zero;
    m[9] = zero;
    m[10] = one;
    m[11] = zero;
    m[12] = zero;
    m[13] = zero;
    m[14] = zero;
    m[15] = one;
    fn_8028E98C(m);
    void* fx = ParticleEmitter_Create(p + 0x1a8, &F(Vec3f, p, 0x68), 0, 0, 0, 0, 0, 0, -1);
    F(void*, p, 0x3c) = fx;
    if (!fx) return 0;
    Emitter__Deactivate(fx);
    if (!fn_80038620(p)) return 0;
    if (F(unsigned, F(char*, p, 0x8), 0x4c) & 0x8000000) F(unsigned, p, 0x130) |= 0x8000000;
    return fn_80038530(p);
}
