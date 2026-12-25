#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Msg { S32 type; S32 kind; Vec3f pos; F32 r1, r2, r3; S32 pad[2]; Msg() { type = 0; kind = -1; } };
struct Def { char pad[8]; F32 r3; F32 r2; };
extern "C" {
extern char lbl_803D617C[];
extern char gEvents[];
extern char lbl_80354894[];
extern GP(char) gCameraMgr;
void fn_80278990(char*, char*);
int fn_80088880(int, int, Vec3f*);
int ParticleEffect_Spawn(char*, void*, void*, int, int, float, float, int, float, float, int, int, int, int);
void fn_801CA8D4(char*, int, Msg*, char*);
void fn_80215348(float, float, float, float, float, char*, Vec3f*);
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; char pad3a4[0x38fc - 0x3a4]; S32 fx; };
extern "C" Globals* gWorld;
// Explode: broadcast the blast (message 0xb0015), free the sound, ground decal, death effect in
// the water worlds, and a camera shake (owns its literals).
extern "C" void fn_8007A24C(char* o, void* a, void* b, int quiet)
{
    Msg m;
    m.type = 2;
    m.kind = **F(GP(S32)*, o, 0x34c);
    m.pos = F(Vec3f, o, 0x34);
    Def* d = F(Def*, o, 0x36c);
    m.r1 = d->r2 * 0.5f;
    m.r2 = d->r2;
    m.r3 = d->r3;
    if (F(char*, o, 0x420)) {
        fn_80278990(lbl_803D617C, F(char*, o, 0x420));
        if (F(char*, o, 0x420)) delete F(char*, o, 0x420);
        F(char*, o, 0x420) = 0;
    }
    Vec3f* p = &F(Vec3f, o, 0x34);
    Vec3f q;
    if (F(int, o, 0x458)) {
        float x = p->x, z = p->z;
        q.x = x;
        q.y = F(float, o, 0x41c);
        q.z = z;
        fn_80088880(gWorld->fx, 0, &q);
    }
    if (quiet == 0) {
        int w = gWorld->info->world;
        if (w == 0 || w == 3 || w == 5) ParticleEffect_Spawn(lbl_80354894, a, b, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    fn_801CA8D4(gEvents, 0xb0015, &m, o);
    q = F(Vec3f, o, 0x34);
    fn_80215348(0.6f, 0.25f, 20.0f, 3.0f, 15.0f, gCameraMgr, &q);
}
