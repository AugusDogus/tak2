#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3i { S32 x, y, z; };
struct Seg { Vec3f a; Vec3f b; Seg(const Vec3f& p, const Vec3f& q) : a(p), b(q) {} Seg() {} };
struct HitRec { Vec3f p; Vec3f n; S32 a, b; };
struct Def { char pad[0x1c]; GP(char) trail; S32 pad20; F32 trailTime; char pad28[0x54 - 0x28];
    GFN(void, onHit, (char*, Vec3f*, Vec3f*, int)); };
extern "C" {
extern F32 lbl_803D5280[];
extern Vec3f lbl_803D6148[];
extern GP(char) lbl_80405948;
extern GP(char) lbl_804060DC;
extern GP(char) lbl_80404F64;
extern char lbl_8035485C[];
void fn_8007FA3C(char*);
void fn_8007F890(char*, char*, Vec3f*, int);
void fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
int fn_802DD678(char*, Seg*, HitRec*, int);   // in a2=6f
int fn_802FC184(char*, Seg*, HitRec*, int);   // in a2=6f
void fn_80088880(int, int, Vec3f*);
void fn_801C0BFC(char*, Vec3f*, int);
}
static inline int IsDead(char* a) { int dead = 0; if (F(int, a, 0x8c) && F(int, a, 0x90) <= 0) dead = 1; return dead; }
// Projectile/thrown-object update: follow the carrier, expire, trail effect, and the water/ground
// test along the frame's movement (splash, hit hook, bounce once) (owns its literals).
extern "C" void fn_80079DB4(char* o)
{
    if (F(int, o, 0x44c)) return;
    if (F(char*, o, 0x3c4)) {
        if (IsDead(F(char*, o, 0x3c4)) || !(F(float, F(char*, o, 0x3c4), 0x114) <= 0.0f)) {
            fn_8007FA3C(o);
            return;
        }
        F(V3i, F(char*, o, 0x3c4), 0x34) = F(V3i, o, 0x34);
    }
    float now = lbl_803D5280[0];
    if (!(now <= F(float, o, 0x360))) {
        fn_8007F890(o, o + 0x34, lbl_803D6148, 0);
        return;
    }
    if (!(now <= F(float, o, 0x368)) && *F(Def*, o, 0x36c)->trail) {
        fn_8028D774(F(Def*, o, 0x36c)->trail, o + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        F(float, o, 0x368) = now + F(Def*, o, 0x36c)->trailTime;
    }
    HitRec hit;
    Seg s(F(Vec3f, o, 0x34), F(Vec3f, o, 0x3b8));
    if (F(int, o, 0x454)) {
        if (fn_802DD678(lbl_80405948, &s, &hit, 0) || fn_802FC184(lbl_804060DC, &s, &hit, 0) != -1) {
            Vec3f* p = &hit.p;
            fn_80088880(F(int, lbl_80404F64, 0x38fc), 2, p);
            fn_801C0BFC(lbl_8035485C, p, 0);
            if (F(Def*, o, 0x36c)->onHit) F(Def*, o, 0x36c)->onHit(o, p, lbl_803D6148, 0);
            Vec3f* v = &F(Vec3f, o, 0x64);
            if (!(v->y > 0.0f)) {
                F(int, o, 0x454) = 0;
                F(int, o, 0x458) = 1;
                F(float, o, 0x41c) = p->y;
                v->x = 0.0f;
                v->z = 0.0f;
                v->y = v->y * 0.5f;
            } else
                F(int, o, 0x458) = 0;
        }
    }
    F(V3i, o, 0x3b8) = F(V3i, o, 0x34);
    F(int, o, 0x450) = 0;
}
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0x92600000,0x9260008c=1,0x92600090=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0x92600000,0x9260008c=0,0x92600114=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0x92600000,0x9260008c=1,0x92600090=3,0x92600114=0,a1+0x454=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x360=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x368=0,a1+0x454=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x368=0,0x92720000=0,a1+0x454=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x454=1,a1+0x68=0x3f800000 PPC_RET=fn_802DD678=1
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x454=1,a1+0x68=0x3f800000,0x92700054=0x800034A0 PPC_RET=fn_802DD678=0,fn_802FC184=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x454=1,a1+0x68=0xbf800000 PPC_RET=fn_802DD678=1
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x454=1,a1+0x68=0xbf800000,0x92700054=0x800034A0 PPC_RET=fn_802DD678=0,fn_802FC184=0
// ppcdiff-run: PPC_POKE=a1+0x44c=0,0x803D5280=0x41200000,a1+0x360=0x42c80000,a1+0x368=0x42c80000,a1+0x36c=0x92700000,0x9270001c=0x92720000,0x92720000=0x41000000,0x92700054=0,0x80404F64=0x92400000,a1+0x3c4=0,a1+0x454=1 PPC_RET=fn_802DD678=0,fn_802FC184=0xffffffff
