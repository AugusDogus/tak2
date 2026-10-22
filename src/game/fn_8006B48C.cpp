#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/segquery.h"
#include "game/pool.h"
#include "game/vtab.h"
// SurfMap of rayhit.h, as a vtab.h class so the port converter calls it through the guest vtable (slot 11, entry +0x60)
struct SurfMapV { VS8(s) VS3(t) virtual int Surface(Vec3f* p, Vec3f* dir, int); };
// Surface name table (lbl_80405780: vptr at +4, entry 0 = name of a surface id).
struct SurfNames { S32 pad; virtual const char* Name(int); };
// Collision results' owners: vptr at +0x30, entry +0x20 = debug-mark the result.
struct ColObj { char pad[0x30]; virtual void s0(); virtual void s1(); virtual void s2(); virtual void Mark(char*); };
extern "C" {
extern F32 lbl_803A9394;               // probe length (190)
extern GP(SurfNames) lbl_80405780;
extern GP(char) lbl_80405778;
extern GP(char) lbl_8040572C;               // player records (camera matrix at +0, position +0x40)
extern S32 lbl_80405BE4;
extern S32 lbl_803C5CBC[];               // box query filter
extern char lbl_80368728[];              // box query vtable
extern char lbl_803520A8[], lbl_803520C0[], lbl_803520CC[], lbl_803520F0[], lbl_80352114[],
    lbl_8034C354[], lbl_8035212C[], lbl_8035213C[];
char* fn_802D6284(const char*, ...);     // format into a static buffer
void fn_8006E1B8(int line, const char*); // debug text line (empty in this build)
void fn_8020EB48(char*, Vec3f*);         // out a2=3
void fn_801BE16C(Vec3f*, Vec3f*, int, int, int, float);   // debug arrow
void fn_8002E9AC(void*, int);            // segment query dtor
void fn_80183B80(void*, int);            // box query dtor
void fn_8021D378(void* mgr, void* node, void* pool, void* query);   // cast; sets a2+0x14 sets a4+0x88 (R+0x2c hit primitive)
void fn_8021D828(char*, char*, char*, void*, char*, int);   // filtered cast; sets a2+0x14; in a4=30 (only called with the 0x78-byte box query here)
void fn_80237434(char*, int);
void fn_802374D4(char*, int);
void fn_802367E4(char*);
}
// SegQueryCast with the pool limit copy (+0x14) and either cast function
static inline char* BoxCast(RayQuery* rq, int mode2)
{
    char* mgr = lbl_80405750;
    char* pool = mgr + 0x4;
    char* n;
    if (pool) {
        int top = F(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= F(unsigned, pool, 0x14)) {
            n = 0;
        } else {
            n = F(char*, mgr, 4) + top;
            F(int, n, 0x4) = F(int, pool, 0x10);
            int t = F(int, pool, 0xc);
            F(int, pool, 0x10) = t;
            F(int, pool, 0xc) = t + 0x18;
            F(int, n, 0x8) = t + 0x18;
            F(int, n, 0xc) = F(int, pool, 0xc);
        }
        if (n) { F(int, n, 0x14) = 0; F(void*, n, 0x10) = lbl_80344E50; F(char*, n, 0x0) = pool; }
    } else {
        n = (char*)fn_801BB8D8(0x18);
        F(char*, n, 0x0) = pool;
        F(char*, n, 0x14) = pool;
        F(void*, n, 0x10) = lbl_80344E50;
    }
    if (!n) return 0;
    if (mode2) fn_8021D828(mgr, n, pool, rq, lbl_80405778 + 0x14, F(int, lbl_80405778, 0x14));
    else fn_8021D378(mgr, n, pool, rq);
    if (!F(int, n, 0x14)) {
        PoolDelete(n);
        return 0;
    }
    return n;
}

// Debug probes (when enabled): self+0x530 casts a segment from the camera along its view
// direction and prints the hit (position, object name, origin, the surface normal transformed
// by the object, surface name) with an arrow at the hit; self+0x52c collects the objects in a
// 5-unit box 5 units in front of the camera with one of four filters and marks them (mode 4
// tweaks the first hit's model instead).
extern "C" void fn_8006B48C(char* self)
{
    if (F(int, self, 0x530)) {
        char* cam = lbl_8040572C;
        Vec3f fwd = F(Vec3f, cam + 0x4c, 0x18);
        Vec3f f2 = fwd;
        RayQuery rq;
        char* Q = (char*)&rq;
        char* R = Q + 0x5c;
        SegQueryInitBase(&rq, 0.0f, 1.0f);
        float k = -lbl_803A9394;
        Vec3f dir(f2.x * k, f2.y * k, f2.z * k);
        F(Vec3f, R, 0x04) = F(Vec3f, lbl_8040572C, 0x40);
        F(Vec3f, R, 0x10) = dir;
        F(unsigned, R, 0x1c) = RqIns(F(unsigned, R, 0x1c), lbl_80406FC4, lbl_80406FD8);
        HitRec h;
        char* node = RayQueryCastNode(&rq);
        int ok;
        if (!node) {
            h.sub = 0;
            ok = 0;
        } else {
            ok = HitFill(&rq, node, &h);
        }
        if (ok) {
            fn_8006E1B8(3, fn_802D6284(lbl_803520A8, h.pos.x, h.pos.y, h.pos.z));
            int surf;
            if (h.sub) {
                char* o = (char*)h.sub;
                Vec3f nd(-h.nrm.x, -h.nrm.y, -h.nrm.z);
                surf = F(SurfMapV*, o, 0x98)->Surface(&h.pos, &nd, -1);
                fn_8006E1B8(5, fn_802D6284(lbl_803520C0, F(char*, F(char*, o, 0x80), 0x94) + 0x20));
                fn_8020EB48(F(char*, o, 0x80) + 0x10, &nd);
                char* m = F(char*, o, 0x80) + 0x10;
                fn_8006E1B8(1, fn_802D6284(lbl_803520CC, F(float, m, 0x30), F(float, m, 0x34), F(float, m, 0x38)));
                fn_8006E1B8(2, fn_802D6284(lbl_803520F0, nd.x, nd.y, nd.z));
            } else {
                surf = h.surf;
                fn_8006E1B8(5, fn_802D6284(lbl_80352114));
                fn_8006E1B8(1, fn_802D6284(lbl_8034C354));
                fn_8006E1B8(2, fn_802D6284(lbl_8034C354));
            }
            if (surf == 0xff) fn_8006E1B8(4, fn_802D6284(lbl_8035212C, lbl_8035213C));
            else fn_8006E1B8(4, fn_802D6284(lbl_8035212C, lbl_80405780->Name(surf)));
            fn_801BE16C(&h.pos, &h.nrm, 5, 1, 3, 1.0f);
        }
        fn_8002E9AC(&rq, 2);
    }
    if (F(int, self, 0x52c)) {
        // centre: camera-space (0, 0, -5) in world space
        Vec3f v(0.0f, 0.0f, -5.0f);
        F32* M = (F32*)lbl_8040572C;
        Vec3f d(v.x - M[12], v.y - M[13], v.z - M[14]);
        Vec3f c(d.x * M[0] + d.y * M[1] + d.z * M[2],
                d.x * M[4] + d.y * M[5] + d.z * M[6],
                d.x * M[8] + d.y * M[9] + d.z * M[10]);
        v = c;
        Vec3f ext(5.0f, 5.0f, 5.0f);
        RayQuery bq;
        char* Q = (char*)&bq;
        char* R = Q + 0x5c;
        F(int, Q, 0x00) = lbl_803C5CBC[0];
        F(int, Q, 0x04) = lbl_803C5CBC[1];
        F(int, Q, 0x08) = lbl_803C5CBC[2];
        F(int, Q, 0x0c) = lbl_803C5CBC[3];
        F(int, Q, 0x10) = lbl_80405BBC;
        F(int, Q, 0x14) = lbl_80405BEC;
        F(int, Q, 0x18) = lbl_80405BBC;
        F(int, Q, 0x1c) = lbl_80405BBC;
        F(int, Q, 0x20) = lbl_80405BBC;
        F(int, Q, 0x24) = 1;
        F(int, Q, 0x28) = 0;
        F(int, Q, 0x2c) = 0;
        F(void*, Q, 0x30) = lbl_80381640;
        F(void*, Q, 0x30) = lbl_8037FC10;
        F(void*, Q, 0x38) = lbl_80344E68;
        F(int, Q, 0x3c) = 0;
        F(int, Q, 0x48) = 0;
        F(int, Q, 0x4c) = 0;
        F(int, Q, 0x50) = 0;
        F(int, Q, 0x54) = 0;
        F(int, Q, 0x58) = -1;
        F(int, Q, 0x10) |= lbl_80405BC8;
        F(int, Q, 0x40) = 0;
        F(int, Q, 0x44) = 0;
        F(int, Q, 0x24) = 1;
        F(int, Q, 0x28) = 0;
        F(int, Q, 0x34) = 0;
        F(void*, Q, 0x30) = lbl_80368728;
        F(int, R, 0) = 3;
        F(int, Q, 0x34) = 1;
        F(char*, Q, 0x2c) = R;
        F(char*, Q, 0x3c) = R;
        char* sh = F(char*, Q, 0x40);
        if (!sh) {
            F(int, Q, 0x28) = 0;
            F(int, Q, 0x24) = 0;
        } else if (F(int, sh, 0x18) > 1) {
            F(int, Q, 0x24) = 1;
        } else {
            F(int, Q, 0x24) = 0;
            if (F(int, sh, 0x18) == 1) F(int, Q, 0x28) = F(int, F(char*, sh, 0x20), 0);
            else F(int, Q, 0x28) = 0;
        }
        F(int, Q, 0x10) |= lbl_80405BE4;
        F(Vec3f, R, 0x04) = Vec3f(v.x - ext.x, v.y - ext.y, v.z - ext.z);
        F(Vec3f, R, 0x10) = Vec3f(v.x + ext.x, v.y + ext.y, v.z + ext.z);
        SegPoolReset();
        char* n;
        switch (F(int, self, 0x52c)) {
        case 1:
            F(int, Q, 0x1c) = lbl_80405BC0;
            n = BoxCast(&bq, 1);
            goto mark;
        case 2:
            n = BoxCast(&bq, 1);
            goto mark;
        case 3:
            F(int, Q, 0x14) = lbl_80405BC0;
            n = BoxCast(&bq, 0);
        mark:
            if (n) {
                for (char* x = F(char*, n, 0x14); x; x = F(char*, x, 0x28))
                    F(ColObj*, x, 0x18)->Mark(x);
                PoolDelete(n);
            }
            break;
        case 4:
            F(int, Q, 0x14) = lbl_80405BC0;
            n = BoxCast(&bq, 0);
            if (n) {
                char* m = F(char*, F(char*, F(char*, n, 0x14), 0x1c), 0x1c) + 0x28;
                fn_80237434(m, 1);
                fn_802374D4(m, 5);
            }
            break;
        }
        fn_802367E4(lbl_80405750 + 0x6c);
        fn_80183B80(&bq, 2);
    }
}
