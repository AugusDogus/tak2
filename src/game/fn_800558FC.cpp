#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Vec3 { F32 x, y, z; };
struct Name11 { char c[11]; };
struct Small { GP(char) obj; S32 b; };
struct Scene {
    char p0[0xc]; GP(void) xc;
    F32 m[4][4];
    char p50[0x78 - 0x50]; GP(char) obj; char p7c[0x8c - 0x7c]; F32 x8c; GP(void) anim;
    char p94[0xd0 - 0x94]; Name11 name; char pdb[0x174 - 0xdb]; GP(void) x174;
};
extern "C" {
extern Scene lbl_803C5544;              // title-screen scene
extern Name11 lbl_8034FF28;
extern Vec3 lbl_803C5710;               // camera position
extern S32 lbl_804063D0;
extern char lbl_80405F88[];
extern char lbl_8034F3C0[];
extern const F32 lbl_8034FF34[];
extern const F32 lbl_8034FF38[];
extern const F32 lbl_8034FF3C[];
void fn_8026F704(void*, int, int);
void fn_8027509C(Small*, int, int);
void* fn_801BB8D8(unsigned int);        // operator new
void* fn_802B7190(void*, void*, void*, int, int);
void fn_802B742C(void*, int);
void fn_80277234(void*);
void* fn_802B0CAC(int, void*);
void fn_80281E38(const char*, void*, int);
int fn_801CDE94(void*, int);
}

// Set up the title-screen scene: model, animation, camera at the origin with an identity
// transform.
extern "C" void fn_800558FC(void*, int model) {
    Scene* s = &lbl_803C5544;
    fn_8026F704(s, 0, 0);
    Small h;
    fn_8027509C(&h, model, 0);
    s->name = lbl_8034FF28;
    float one = lbl_8034FF34[0];
    s->obj = h.obj;
    s->x8c = one;
    char* o = F(char*, h.obj, 0x64);
    void* a = F(void*, o, 0x38);
    if (a) {
        s->anim = fn_802B7190(fn_801BB8D8(0x30), o, a, 0, -1);
        fn_802B742C(s->anim, 0xf);
    }
    fn_80277234(s);
    s->x174 = fn_802B0CAC(1, s->xc);
    fn_80281E38(lbl_8034F3C0, s, 0);
    float zero = lbl_8034FF3C[0];
    lbl_803C5710.y = zero;
    lbl_803C5710.x = lbl_8034FF38[0];
    lbl_803C5710.z = zero;
    lbl_804063D0 = fn_801CDE94(lbl_80405F88, 100) <= 0x31;
    s->m[0][0] = one; s->m[0][1] = zero; s->m[0][2] = zero; s->m[0][3] = zero;
    s->m[1][0] = zero; s->m[1][1] = one; s->m[1][2] = zero; s->m[1][3] = zero;
    s->m[2][0] = zero; s->m[2][1] = zero; s->m[2][2] = one; s->m[2][3] = zero;
    s->m[3][0] = lbl_803C5710.x; s->m[3][1] = lbl_803C5710.y; s->m[3][2] = lbl_803C5710.z; s->m[3][3] = one;
}
