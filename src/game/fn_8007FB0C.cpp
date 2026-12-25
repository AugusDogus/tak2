#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Kind { GP(S32) type; char pad4[0xc - 4]; S32 deflected; };
struct Def { F32 life; };
struct Obj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Restart(); virtual void w18(); virtual void w19(); virtual void Refresh(); };
extern "C" {
extern F32 lbl_803D5280[];
extern F32 lbl_80406F68;
float atan2f(float, float);
void fn_8007C440(char*, void*, void*, char*);
void fn_8007C9A0(char*, void*, void*, char*);
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Deflected projectile: thrown items go back to the player, kinds 0x24-0x26/0x28 split, others
// fly back at the guard's attacker at speed 8.5 under new ownership (owns its literals).
extern "C" int fn_8007FB0C(char* o, void* pt, void* nrm, char* hit, int kind)
{
    if (!hit) return 0;
    switch (kind) {
    case 6:
        fn_8007C440(o, pt, nrm, hit);
        F(Kind*, o, 0x34c)->deflected = 0;
        return 0;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x28:
        fn_8007C9A0(o, pt, nrm, hit);
        F(Kind*, o, 0x34c)->deflected = 0;
        return 1;
    }
    Vec3f d;
    Mtx33 m;
    d = F(Vec3f, F(char*, o, 0x374), 0x34) - F(Vec3f, hit, 0x34);
    Yaw(d);
    d.Normalize();
    F(Vec3f, o, 0x64) = d = d * 8.5f;
    F(char*, o, 0x374) = hit;
    F(int, o, 0x42c) = 0;
    F(char*, o, 0x28) = hit;
    F(Kind*, o, 0x34c)->deflected = 0;
    F(float, o, 0x364) = lbl_803D5280[0];
    F(float, o, 0x360) = F(float, o, 0x364) + F(Def*, o, 0x36c)->life + 2.0f;
    F(int, o, 0x378) = 0;
    ((Obj*)o)->Restart();
    ((Obj*)o)->Refresh();
    return 1;
}
