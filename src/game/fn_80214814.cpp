#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x80=0,a1+0x84=1,a1+0x88=0x40000000,a1+0x8c=0x3f800000,a1+0x90=0   // timed lerp path; --sane trials caught the old fused length (4/200)
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
typedef Vec3f V3;
struct Host { char pad[0xc]; VS1(a) virtual void S1(void* o); };
extern "C" {
extern const F32 lbl_8037EFFC[];
extern const F32 lbl_8037F000[];
extern const F32 lbl_803D5278[];
extern const F32 lbl_80406F70[];
float fn_8018D424(float);  // sinf
float fn_8018CF54(float);  // sqrtf
void fn_8021428C(V3* pos, V3* target, V3* up, char* o);  // in a1=3 a2=3 a3=3
V3 fn_80215160(char* o, V3* pos);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)  // out a1=3
}
// Rebuilds the transposed 3x3 at +0x4c and the local position -pos * transposed (+0x40).
static inline void Rebuild(char* o)
{
    float T[9];
    T[0] = F(float, o, 0x0);  T[1] = F(float, o, 0x4);  T[2] = F(float, o, 0x8);
    T[3] = F(float, o, 0x10); T[4] = F(float, o, 0x14); T[5] = F(float, o, 0x18);
    T[6] = F(float, o, 0x20); T[7] = F(float, o, 0x24); T[8] = F(float, o, 0x28);
    F32* Tt = (F32*)(o + 0x4c);
    Tt[0] = T[0]; Tt[1] = T[3]; Tt[2] = T[6];
    Tt[3] = T[1]; Tt[4] = T[4]; Tt[5] = T[7];
    Tt[6] = T[2]; Tt[7] = T[5]; Tt[8] = T[8];
    float nx = -F(float, o, 0x30), ny = -F(float, o, 0x34), nz = -F(float, o, 0x38);
    float x = ny * Tt[3];
    x = nx * Tt[0] + x;
    x = nz * Tt[6] + x;
    float y = ny * Tt[4];
    y = nx * Tt[1] + y;
    y = nz * Tt[7] + y;
    float z = ny * Tt[5];
    z = nx * Tt[2] + z;
    z = nz * Tt[8] + z;
    F(float, o, 0x40) = x;
    F(float, o, 0x44) = y;
    F(float, o, 0x48) = z;
}
extern "C" void fn_80214814(char* o)
{
    Host* h = F(Host*, o, 0x80);
    if (h)
        h->S1(o);
    Rebuild(o);
    float zero = lbl_8037EFFC[0];
    float tm = F(float, o, 0x8c);
    if (!(tm <= zero) && F(int, o, 0x84) != 0) {
        float t = tm - lbl_803D5278[0];
        F(float, o, 0x8c) = t;
        if (!(t >= zero)) {
            int v = F(int, o, 0x90);
            F(float, o, 0x8c) = zero;
            if (v) {
                F(int, o, 0x84) = 0;
                F(int, o, 0x90) = 0;
            }
        }
        float one = lbl_8037F000[0];
        float r = F(float, o, 0x8c) / F(float, o, 0x88);
        r = one - r;
        r = lbl_80406F70[0] * r;
        float s = fn_8018D424(r);
        V3 cur = F(V3, o, 0x40);
        V3 A = F(V3, o, 0x94);
        V3 d(cur.x - A.x, cur.y - A.y, cur.z - A.z);
        V3 ds(d.x * s, d.y * s, d.z * s);
        V3 L1(ds.x + A.x, ds.y + A.y, ds.z + A.z);
        V3 C = F(V3, o, 0xb8);
        V3 nC(-C.x, -C.y, -C.z);
        V3 Q(nC.x + A.x, nC.y + A.y, nC.z + A.z);
        V3 D = F(V3, o, 0x64);
        V3 nD(-D.x, -D.y, -D.z);
        V3 t1(nD.x + cur.x, nD.y + cur.y, nD.z + cur.z);
        V3 t2(t1.x - Q.x, t1.y - Q.y, t1.z - Q.z);
        V3 t3(t2.x * s, t2.y * s, t2.z * s);
        V3 R(t3.x + Q.x, t3.y + Q.y, t3.z + Q.z);
        V3 E = F(V3, o, 0xac);
        V3 Fv = F(V3, o, 0x58);
        V3 u1(Fv.x - E.x, Fv.y - E.y, Fv.z - E.z);
        V3 u2(u1.x * s, u1.y * s, u1.z * s);
        V3 W(u2.x + E.x, u2.y + E.y, u2.z + E.z);
        float len = W.Length();   // squares through a temporary, not fused (as in the original)
        float inv = one / len;
        V3 Wn(W.x * inv, W.y * inv, W.z * inv);
        fn_8021428C(&L1, &R, &Wn, o);
        Rebuild(o);
    }
    if (!(F(float, o, 0xc4) <= lbl_8037EFFC[0])) {
        V3 out;
        out = fn_80215160(o, (V3*)(o + 0x40));
        F(V3, o, 0x40) = out;
        V3 Dv = F(V3, o, 0x64);
        V3 Fv = F(V3, o, 0x58);
        V3 cur = F(V3, o, 0x40);
        V3 diff(cur.x - Dv.x, cur.y - Dv.y, cur.z - Dv.z);
        fn_8021428C((V3*)(o + 0x40), &diff, &Fv, o);
    }
}
