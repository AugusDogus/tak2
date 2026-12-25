#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* strcpy(char*, const char*);
struct Vec3 { F32 x, y, z; };
struct Small { GP(char) obj; S32 b; };
struct Mtx {
    F32 m[4][4];
    void Translation(const Vec3& t) {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][3] = 1.0f;
        m[3][0] = t.x; m[3][1] = t.y; m[3][2] = t.z;
    }
};
struct Scene {
    char p0[0xc]; GP(void) xc;
    Mtx m;
    char p50[0x78 - 0x50]; GP(char) obj; char p7c[0x8c - 0x7c]; F32 x8c; GP(void) anim;
    char p94[0xd0 - 0x94]; char name[11]; char pdb[0x174 - 0xdb]; GP(void) x174;
};
extern "C" {
extern Scene lbl_803C5544;              // title-screen scene
extern Vec3 lbl_803C5710;               // camera position
extern S32 lbl_804063D0;
struct Rng { S32 a, b; };
extern Rng lbl_80405F88;
void Instance__Initialize(void*, int, int);
void Database__ResolveRootObject(Small*, int, int);
void* Heap_New(unsigned int);        // operator new
void* TextureAnim__Init(void*, void*, void*, int, int);
void TextureAnim__SetFrame(void*, int);
void RenderInstance__AllocInstanceData(void*);
void* AnimMixer__Create(int, void*);
int AnimationTable__Load(const char*, void*, int);
int Rand__IntInclusive(void*, int);
}

// Set up the title-screen scene: model, animation, camera at the origin with an identity
// transform.
extern "C" void fn_800558FC(void*, int model) {
    Instance__Initialize(&lbl_803C5544, 0, 0);
    Small h;
    Database__ResolveRootObject(&h, model, 0);
    Scene* s = &lbl_803C5544;
    strcpy(s->name, "LoadingTak");
    s->obj = h.obj;
    s->x8c = 1.0f;
    char* o = F(char*, h.obj, 0x64);
    void* a = F(void*, o, 0x38);
    if (a) {
        s->anim = TextureAnim__Init(Heap_New(0x30), o, a, 0, -1);
        TextureAnim__SetFrame(s->anim, 0xf);
    }
    RenderInstance__AllocInstanceData(s);
    s->x174 = AnimMixer__Create(1, s->xc);
    AnimationTable__Load("players\\dave\\dave.mdb", s, 0);
    lbl_803C5710.x = -2.2f;
    lbl_803C5710.y = 0.0f;
    lbl_803C5710.z = 0.0f;
    lbl_804063D0 = Rand__IntInclusive(&lbl_80405F88, 100) <= 0x31;
    s->m.Translation(lbl_803C5710);
}
