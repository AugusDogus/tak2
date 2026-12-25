#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V3i { S32 x, y, z; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {} };
extern "C" {
extern GP(char) lbl_803A0218[4];         // pickup model names
extern GP(char) lbl_803A0228[4];         // pickup model names in level type 6
extern GP(char) lbl_803A0238[4];         // pickup effect names
extern V3i lbl_803C5EAC[];               // pickup colours
extern char lbl_803551FC[];              // model path format
extern char lbl_8035520C[];              // object class name
extern char lbl_80355214[];              // animation name format
extern char lbl_8035521C[];              // animation set name
extern char* gWorld;               // game globals
char* CreateActorByTypeName(const char* name);     // create an object by class name
int ActorTypeIdFromName(const char*);            // type id by name, -1 if none
Flags fn_80087624(const char* name);     // class flags by name
int sprintf(char*, const char*, ...);       // out a1=4   (sprintf)
void fn_8020206C(char*, const char*);
void fn_8020679C(char*, V3i*);           // in a2=3
void fn_80206BCC(char*, float);
void fn_80206BE4(void* o, float t, float b, int id);
void fn_8020C020(char* p, int v);
void CActor_MarkForDeath(void*, float);
void fn_8023B620(char*, Vec3f*, F32*);   // in a2=3 a3=9
int fn_8023B764(void* g, char* a, char* b, char* c, int v, int z, int w);
int fn_8023B800(char*, int, int, int, int, int);
void fn_80252418(char*);
int dblFind(char*);                  // file exists
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
void TextureAnim__RefreshUvFlag(char* p);
int fn_802B7EE4(void);
char* TextureAnim__CreateForSet(int v);
}
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS5(f) virtual void S45(); };
// Spawns pickup number idx at pos: when the level's model for it exists (the level-type-6 table or the normal one),
// an object of class lbl_8035520C is created there with that model, class id and flags, collision bits, its colour,
// a material (created on demand) with +0x24 = 0.5, and its animation; then the pickup's effect is played. Returns 0
// only when the model file or the object could not be had.
extern "C" int fn_80088880(void* unused, int idx, Vec3f* pos)
{
    char* name = F(S32, F(GP(char), gWorld, 0x3a0), 4) == 6 ? (char*)lbl_803A0228[idx] : (char*)lbl_803A0218[idx];
    if (name != 0 && name[0] != 0) {
        PORT_TEMP0(char, path[0x68]);
        sprintf(path, lbl_803551FC, name);
        if (dblFind(path) == 0)
            return 0;
        char* o = CreateActorByTypeName(lbl_8035520C);
        if (o == 0)
            return 0;
        PORT_TEMP0(F32, I[9]);
        I[0] = 1.0f; I[1] = 0.0f; I[2] = 0.0f;
        I[3] = 0.0f; I[4] = 1.0f; I[5] = 0.0f;
        I[6] = 0.0f; I[7] = 0.0f; I[8] = 1.0f;
        fn_8023B620(o, pos, I);
        fn_8020206C(o, name);
        ((Obj*)o)->S45();
        F(S32, o, 0x1fc) = ActorTypeIdFromName(lbl_8035520C);
        Flags fl = fn_80087624(lbl_8035520C);
        F(U32, o, 0x10) |= fl.v;
        fn_80252418(o);
        F(U16, F(GP(char), o, 0x80), 2) |= 0x400;
        F(U16, F(GP(char), o, 0x80), 2) |= 0x2000;
        F(U8, F(GP(char), o, 0x80), 1) |= 2;
        PORT_TEMP0(V3i, col);
        col = lbl_803C5EAC[idx];
        fn_8020679C(o, &col);
        char* m = F(GP(char), o, 0x80);
        if (F(GP(char), m, 0x90) == 0)
            F(GP(char), m, 0x90) = TextureAnim__CreateForSet(fn_802B7EE4());
        char* mat = F(GP(char), F(GP(char), o, 0x80), 0x90);
        F(F32, mat, 0x24) = 0.5f;
        TextureAnim__RefreshUvFlag(mat);
        PORT_TEMP0(char, anim[0x64]);
        sprintf(anim, lbl_80355214, (char*)lbl_803A0218[idx]);
        fn_8023B764(o, lbl_8035521C, anim, 0, 0, 0, 0xffff);
        fn_8023B800(o, 0, 0x20, 1, 0, 0);
        fn_80206BCC(o, 0.0f);
        fn_80206BE4(o, 1.0f, 0.10000000149011612f, 0);
        F(F32, o, 0x3e8) = 0.10000000149011612f;
        fn_8020C020(o, 1);
        CActor_MarkForDeath(o, 0.5f);
    }
    ParticleEffect_Spawn((char*)lbl_803A0238[idx], pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    return 1;
}
