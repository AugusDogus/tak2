#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/rayhit.h"
// The virtual calls here take one-word out parameters (and a hit record): compare one word behind each stack pointer.
// ppcdiff: vfill=9 vstk=1
struct GroundProbe { char pad[4]; virtual void P0(); virtual void Probe(HitRec* h); };          // slot 1
struct HeightFix { char pad[4]; virtual void Fix(F32* y); };                                     // slot 0
struct FlagSink { char pad[4]; virtual void Set(S32* v); };                                      // slot 0
struct Rec4 { S32 w[4]; };
struct RecSink { char pad[4]; virtual void Set(Rec4* r); };                                      // slot 0
struct Mover { char pad[4]; virtual void M0(); virtual void M1(); virtual void Place(Vec3f* p, float yaw); };   // slot 2
extern "C" {
extern const F32 lbl_80406F68;         // pi
extern const F32 lbl_80406F6C;         // 2 pi
extern char lbl_8035BB80[], lbl_80361614[], lbl_80360DEC[], lbl_80361620[], lbl_8036077C[];   // animation variable names
void fn_8010F520(char*, int);
void fn_801150F4(char*, const char*, int, int);
void fn_8011512C(char*, const char*, float, int);
void fn_8013C2A4(char*, int);
void fn_8013C37C(char*, void*);
void fn_8013C474(char* self, char* carrier, Vec3f* pos, Vec3f* out);   // in a3=3 out a4=3
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float W(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f))
        a = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(a, -pi)) {
        do {
            a += lbl_80406F6C;
        } while (OLt(a, -pi));
    }
    if (!OLe(a, pi)) {
        do {
            a -= lbl_80406F6C;
        } while (OGt(a, pi));
    }
    return a;
}
// Place the player at `pos` facing `yaw`: heading and body matrix, zero velocities, ground probe under the new spot
// (snapping the height and taking over the ground / carrier when the surface is walkable), reset of the movement
// flags and animation variables, and the same placement for the movement sub-object (s+0x640).
extern "C" void fn_80130C50(char* s, Vec3f* pos, float yaw)
{
    F(F32, F(GP(char), s, 0), 0x36c) = W(yaw);
    char* own = F(GP(char), s, 0);
    float a = F(F32, own, 0x36c);
    float sn = fn_8018D424(a), cs = fn_8018D25C(a);
    char* m = own + 0x40;
    F(F32, m, 0x00) = cs;
    F(F32, m, 0x08) = -sn;
    F(F32, m, 0x04) = 0.0f;
    F(F32, m, 0x0c) = 0.0f;
    F(F32, m, 0x20) = cs;
    F(F32, m, 0x10) = 1.0f;
    F(F32, m, 0x18) = sn;
    F(F32, m, 0x14) = 0.0f;
    F(F32, m, 0x1c) = 0.0f;
    {
        U32 x = F(U32, pos, 0);
        U32 z = F(U32, pos, 8);
        U32 y = F(U32, pos, 4);
        own = F(GP(char), s, 0);
        F(U32, own, 0x34) = x;
        F(U32, own, 0x3c) = z;
        F(U32, own, 0x38) = y;
    }
    own = F(GP(char), s, 0);
    F(F32, own, 0x64) = 0.0f;
    F(F32, own, 0x6c) = 0.0f;
    F(F32, own, 0x68) = 0.0f;
    own = F(GP(char), s, 0);
    F(F32, own, 0x70) = 0.0f;
    F(F32, own, 0x78) = 0.0f;
    F(F32, own, 0x74) = 0.0f;
    F(F32, s, 0x28b0) = 0.0f;
    F(F32, s, 0x28b8) = 0.0f;
    F(F32, s, 0x28b4) = 0.0f;
    own = F(GP(char), s, 0);
    PORT_TEMP0(HitRec, h);
    F(F32, s, 0x27ec) = F(F32, own, 0x36c);
    h.sub = 0;
    ((GroundProbe*)F(GP(char), own, 0x3c0))->Probe(&h);
    if (h.surf != 0xff) {
        F(F32, F(GP(char), s, 0), 0x38) = h.pos.y;
        PORT_TEMP0(F32, y);
        y = h.pos.y;
        ((HeightFix*)F(GP(char), F(GP(char), s, 0), 0x3c4))->Fix(&y);
        h.pos.y = y;
    }
    {
        own = F(GP(char), s, 0);
        U32 x = F(U32, own, 0x34);
        U32 z = F(U32, own, 0x3c);
        U32 y = F(U32, own, 0x38);
        F(U32, s, 0x2844) = x;
        F(U32, s, 0x2848) = y;
        F(U32, s, 0x284c) = z;
    }
    F(S32, s, 0x28d4) = 0;
    F(F32, s, 0x28d8) = 0.0f;
    if (h.surf != 0xff && !OLt(h.nrm.y, 1e-6f)) {
        fn_8013C2A4(s, h.sub);
        fn_8013C37C(s, &h);
        char* c = F(GP(char), s, 0x2828);
        if (c != 0) {
            Vec3f w = F(Vec3f, c, 0x70) * F(Mtx33, c, 0x40);
            own = F(GP(char), s, 0);
            F(F32, own, 0x70) = 0.0f;
            F(F32, own, 0x78) = 0.0f;
            F(F32, own, 0x74) = w.y;
            fn_8013C474(s, F(GP(char), s, 0x2828), (Vec3f*)(s + 0x2844), (Vec3f*)(F(GP(char), s, 0) + 0x64));
        }
        F(S32, s, 0x2824) = 1;
    } else {
        fn_8013C2A4(s, 0);
        F(S32, s, 0x2824) = 0;
        F(F32, s, 0x2830) = 0.0f;
    }
    own = F(GP(char), s, 0);
    F(F32, s, 0x28e8) = F(F32, own, 0x68);
    ((FlagSink*)F(GP(char), own, 0x3bc))->Set((S32*)(s + 0x2824));
    PORT_TEMP0(S32, one);
    one = 1;
    ((FlagSink*)F(GP(char), F(GP(char), s, 0), 0x3e0))->Set(&one);
    fn_8010F520(F(GP(char), s, 0), 0);
    PORT_TEMP0(Rec4, r);
    r.w[3] = 0;
    ((RecSink*)F(GP(char), F(GP(char), s, 0), 0x3e4))->Set(&r);
    fn_801150F4(F(GP(char), s, 0), lbl_8035BB80, F(S32, s, 0x2824) != 0 ? 1 : 0, 0);
    fn_8011512C(F(GP(char), s, 0), lbl_80361614, 0.0f, 0);
    fn_8011512C(F(GP(char), s, 0), lbl_80360DEC, 0.0f, 0);
    fn_8011512C(F(GP(char), s, 0), lbl_80361620, 0.0f, 0);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    char* sub = s + 0x640;
    F(GP(char), s, 0x63c) = sub;
    ((Mover*)sub)->Place(pos, yaw);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=7.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=-2.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=-9.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=0.5 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=2000.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=2000.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=7.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=0.5 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=7.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000,f1=-9.0 PPC_POKE=a1+0=0x92600000,a1+0x2828=0
