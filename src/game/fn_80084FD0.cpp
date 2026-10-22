#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/rayquery.h"
#include "game/pool.h"
struct Node3 { char pad[0]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void Hide(); };
// Hit collector for the beam query (the query's R+0x20): count, capacity, array.
struct HitList { S32 f0; S32 count; S32 cap; GP(GP(char)) data; };
struct Hits50 { GP(char) a[50]; };
extern "C" {
extern F32 lbl_803D5278;               // frame time
extern S32 lbl_803C5CBC[];               // beam query filter
extern char lbl_80368728[];              // beam query vtable
extern S32 lbl_80405BC0, lbl_80405BFC, lbl_80405C00, lbl_80405C0C;
int fn_80084CB0(char*);
Vec3f fn_80086178(char*, char*, Vec3f*, unsigned char*);   // muzzle point, bone index to *a5; out a1=3 a5=1
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
void fn_8023BCCC(char*, unsigned char, F32*);    // bone matrix (3x4); out a3=12
void fn_8020CDD8(F32*);                // orthonormalise
void fn_80239DD0(char*, float);
int fn_80289EA8(int, int);
void fn_80289F10(int, int);
void fn_80239E6C(char*, Vec3f*, Vec3f*, int);   // out a2=3 a3=3
void fn_80239E04(char*, HitList*);   // ign a2=0 a2=3 (word 0 = query +0x78 is never written by the original; word 3 = data pointer to the local hits[] buffer, which holds stale stack while count (word 1, compared) is 0)
void fn_80239CBC(char*);
void fn_80183B80(void*, int);            // beam query dtor
void fn_802B0D6C(char*, int, int);
}
static inline char* Lod(char* m, float d)
{
    if (!(F(U16, m, 2) & 4)) return F(GP(char), m, 0x78);
    char* l = F(GP(char), m, 0x78);
    if (!(d >= F(F32, l, 8))) return F(GP(char), l, 0);
    if (!(d >= F(F32, l, 0xc))) return F(GP(char), l, 4);
    return F(GP(char), l, 8);
}
static inline void MulM(Mtx33& r, const Mtx33& a, const Mtx33& b)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = a.m[i * 3 + 0] * b.m[j] + a.m[i * 3 + 1] * b.m[3 + j] + a.m[i * 3 + 2] * b.m[6 + j];
}

// Weapon muzzle update for weapon w held by o: returns 0 while cooling down or when the hand bone
// is degenerate. Gives the muzzle point (*start; owner position when the model has no bones),
// charges w->4c (relative when flag 0x100, capped at 1 unless flag 0x80), builds the muzzle
// orientation M (bone x owner rotation, or the owner rotation) and M2 (fixed angles x M), poses
// the weapon model (scaled by the charge) at the muzzle with its bounds, runs the beam (w->34:
// direction from the aim target, collect up to 50 hit objects), and syncs the model's animation.
extern "C" int fn_80084FD0(char* w, char* o, Vec3f* tgt, Mtx33* M, Mtx33* M2, Vec3f* start, int frame, S32*)
{
    int bones = 1;
    if (!F(S32, F(GP(char), o, 0x80), 0xc)) bones = 0;
    if (fn_80084CB0(w)) return 0;
    unsigned char bone;
    if (bones) *start = fn_80086178(w, o, tgt, &bone);
    else *start = F(Vec3f, o, 0x34);
    char* def = F(GP(char), w, 0);
    float rate;
    if (F(U32, def, 0x40) & 0x100) rate = F(F32, w, 0x4c) * F(F32, def, 0x30);
    else rate = F(F32, def, 0x30);
    F(F32, w, 0x4c) = rate * lbl_803D5278 + F(F32, w, 0x4c);
    if (!(F(U32, F(GP(char), w, 0), 0x40) & 0x80) && F(F32, w, 0x4c) > 1.0f) F(F32, w, 0x4c) = 1.0f;
    Mtx33 E;
    E.m[0] = 1.0f; E.m[1] = 0.0f; E.m[2] = 0.0f;
    E.m[3] = 0.0f; E.m[4] = 1.0f; E.m[5] = 0.0f;
    E.m[6] = 0.0f; E.m[7] = 0.0f; E.m[8] = 1.0f;
    Vec3f& ang = F(Vec3f, F(GP(char), w, 0), 0x14);
    if ((ang * ang).Ref().Sum() > 0.0f) {
        float a = ang.x;
        float s0 = fn_8018D424(a), c0 = fn_8018D25C(a);
        a = ang.y;
        float s1 = fn_8018D424(a), c1 = fn_8018D25C(a);
        a = ang.z;
        float s2 = fn_8018D424(a), c2 = fn_8018D25C(a);
        E.m[0] = c1 * c2;
        E.m[1] = s2;
        E.m[2] = -s1 * c2;
        E.m[3] = -c0 * c1 * s2 + s0 * s1;
        E.m[4] = c0 * c2;
        E.m[5] = c0 * s1 * s2 + s0 * c1;
        E.m[6] = s0 * c1 * s2 + c0 * s1;
        E.m[7] = -s0 * c2;
        E.m[8] = -s0 * s1 * s2 + c0 * c1;
    }
    if (!(F(U32, F(GP(char), w, 0), 0x40) & 0x4000) && bones) {
        float B[12];
        fn_8023BCCC(o, bone, B);
        if (!(__builtin_fabsf(B[0]) >= 1e-7f) && !(__builtin_fabsf(B[4]) >= 1e-7f) && !(__builtin_fabsf(B[8]) >= 1e-7f))
            return 0;
        fn_8020CDD8(B);
        Mtx33 b3;
        for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) b3.m[i * 3 + j] = B[i * 3 + j];
        Mtx33 r;
        MulM(r, b3, F(Mtx33, o, 0x40));
        *M = r;
    } else {
        *M = F(Mtx33, o, 0x40);
    }
    Mtx33 S;
    for (int i = 0; i < 9; i++) S.m[i] = M->m[i] * F(F32, w, 0x4c);
    Mtx33 Fm;
    MulM(Fm, E, S);
    F32* mm = (F32*)(F(GP(char), w, 0x30) + 0x10);
    mm[0] = Fm.m[0]; mm[1] = Fm.m[1]; mm[2] = Fm.m[2]; mm[3] = 0.0f;
    mm[4] = Fm.m[3]; mm[5] = Fm.m[4]; mm[6] = Fm.m[5]; mm[7] = 0.0f;
    mm[8] = Fm.m[6]; mm[9] = Fm.m[7]; mm[10] = Fm.m[8];
    mm[11] = 0.0f; mm[12] = 0.0f; mm[13] = 0.0f; mm[14] = 0.0f; mm[15] = 1.0f;
    Mtx33 em;
    MulM(em, E, *M);
    *M2 = em;
    Vec3f off = F(Vec3f, F(GP(char), w, 0), 8) * *M;
    Vec3f mp = *start + off;
    mm = (F32*)(F(GP(char), w, 0x30) + 0x10);
    mm[12] = mp.x;
    mm[13] = mp.y;
    mm[14] = mp.z;
    if (F(S32, F(GP(char), w, 0), 4)) {
        char* mdl = F(GP(char), w, 0x30);
        if (F(U8, mdl, 1) & 0x20) {
            ((Node3*)F(GP(char), mdl, 0x78))->Hide();
        } else {
            char* l = Lod(mdl, 0.0f);
            if (l) {
                Vec3f c = F(Vec3f, l, 4);
                float (*X)[4] = (float (*)[4])(mdl + 0x10);
                F(Vec3f, mdl, 0x50) = Vec3f(c.x * X[0][0] + c.y * X[1][0] + c.z * X[2][0] + X[3][0],
                                            c.x * X[0][1] + c.y * X[1][1] + c.z * X[2][1] + X[3][1],
                                            c.x * X[0][2] + c.y * X[1][2] + c.z * X[2][2] + X[3][2]);
                float r = F(F32, mdl, 0x5c);
                Vec3f& ctr = F(Vec3f, mdl, 0x50);
                F(Vec3f, mdl, 0x60) = Vec3f(ctr.x - r, ctr.y - r, ctr.z - r);
                r = F(F32, mdl, 0x5c);
                F(Vec3f, mdl, 0x6c) = Vec3f(ctr.x + r, ctr.y + r, ctr.z + r);
            }
        }
    }
    if (F(GP(char), w, 0x34)) {
        // aim/dir are only set on the target path; otherwise the original passes stale stack
        // slots (earlier temporaries) to the beam and the query. Left uninitialised here.
        Vec3f dir;
        Vec3f aim;
        if (F(S32, w, 0x38)) {
            char* t = F(GP(char), F(GP(char), w, 0x34), 0);
            float k = F(F32, t, 0x6c);
            if (IsZero(k, 1.0f)) {
                aim = F(Vec3f, F(GP(char), t, 0x3c), 0x2ac);
            } else {
                dir = F(Vec3f, F(GP(char), t, 0xc), 0x160) - F(Vec3f, F(GP(char), t, 0x3c), 0x2a0);
                aim = dir * (1.0f / k);
            }
            F(Vec3f, w, 0x3c) = aim;
        }
        fn_80239DD0(F(GP(char), w, 0x34), lbl_803D5278);
        if (fn_80289EA8(0, 0x10)) fn_80289F10(0, 0);
        fn_80239E6C(F(GP(char), w, 0x34), &aim, &dir, 0);
        RayQuery rq;
        char* Q = (char*)&rq;
        char* R = Q + 0x5c;
        F(S32, Q, 0x00) = lbl_803C5CBC[0];
        F(S32, Q, 0x04) = lbl_803C5CBC[1];
        F(S32, Q, 0x08) = lbl_803C5CBC[2];
        F(S32, Q, 0x0c) = lbl_803C5CBC[3];
        F(S32, Q, 0x10) = lbl_80405BBC;
        F(S32, Q, 0x14) = lbl_80405BEC;
        F(S32, Q, 0x18) = lbl_80405BBC;
        F(S32, Q, 0x1c) = lbl_80405BBC;
        F(S32, Q, 0x20) = lbl_80405BBC;
        F(S32, Q, 0x24) = 1;
        F(S32, Q, 0x28) = 0;
        F(S32, Q, 0x2c) = 0;
        F(GP(void), Q, 0x30) = lbl_80381640;
        F(GP(void), Q, 0x30) = lbl_8037FC10;
        F(GP(void), Q, 0x38) = lbl_80344E68;
        F(S32, Q, 0x3c) = 0;
        F(S32, Q, 0x48) = 0;
        F(S32, Q, 0x4c) = 0;
        F(S32, Q, 0x50) = 0;
        F(S32, Q, 0x54) = 0;
        F(S32, Q, 0x58) = -1;
        F(S32, Q, 0x10) |= lbl_80405BC8;
        F(S32, Q, 0x40) = 0;
        F(S32, Q, 0x44) = 0;
        F(S32, Q, 0x24) = 1;
        F(S32, Q, 0x28) = 0;
        F(S32, Q, 0x34) = 0;
        F(GP(void), Q, 0x30) = lbl_80368728;
        F(S32, R, 0) = 3;
        F(S32, Q, 0x34) = 1;
        F(GP(char), Q, 0x2c) = R;
        F(GP(char), Q, 0x3c) = R;
        char* sh = F(GP(char), Q, 0x40);
        if (!sh) {
            F(S32, Q, 0x28) = 0;
            F(S32, Q, 0x24) = 0;
        } else if (F(S32, sh, 0x18) > 1) {
            F(S32, Q, 0x24) = 1;
        } else {
            F(S32, Q, 0x24) = 0;
            if (F(S32, sh, 0x18) == 1) F(S32, Q, 0x28) = F(S32, F(GP(char), sh, 0x20), 0);
            else F(S32, Q, 0x28) = 0;
        }
        F(Vec3f, R, 0x04) = aim;
        F(Vec3f, R, 0x10) = dir;
        PORT_TEMP0(Hits50, hitsw);   // the hit buffer is linked into the query record (R+0x1c) and filled by fn_80239E04: guest memory on the host
        GP(char)* hits = hitsw.a;
        HitList* hl = (HitList*)(R + 0x1c);
        hl->count = 0;
        hl->cap = 50;
        hl->data = hits;
        char* mgr = lbl_80405750;
        char* pool = mgr + 4;
        char* blk = F(GP(char), pool, 0x30);
        F(S32, pool, 0xc) = F(S32, blk, 0xc);
        F(S32, pool, 0x10) = F(S32, blk, 0x10);
        F(S32, pool, 0x14) = F(S32, pool, 0x8);
        F(S32, Q, 0x1c) = lbl_80405BC0 | lbl_80405BFC | lbl_80405C00 | lbl_80405C0C;
        char* n;
        if (pool) {
            int top = F(S32, pool, 0xc);
            if ((unsigned)(top + 0x18) >= F(U32, pool, 0x14)) {
                n = 0;
            } else {
                n = F(GP(char), mgr, 4) + top;
                F(S32, n, 4) = F(S32, pool, 0x10);
                int tt = F(S32, pool, 0xc);
                F(S32, pool, 0x10) = tt;
                F(S32, pool, 0xc) = tt + 0x18;
                F(S32, n, 8) = tt + 0x18;
                F(S32, n, 0xc) = F(S32, pool, 0xc);
            }
            if (n) { F(S32, n, 0x14) = 0; F(GP(void), n, 0x10) = lbl_80344E50; F(GP(char), n, 0) = pool; }
        } else {
            n = (char*)fn_801BB8D8(0x18);
            F(GP(char), n, 0) = pool;
            F(GP(char), n, 0x14) = pool;
            F(GP(void), n, 0x10) = lbl_80344E50;
        }
        if (n) {
            fn_8021D378(mgr, n, pool, &rq);
            if (!F(S32, n, 0x14)) {
                PoolDelete(n);
                n = 0;
            }
        }
        if (n) {
            for (char* x = F(GP(char), n, 0x14); x; x = F(GP(char), x, 0x28)) {
                for (char* y = F(GP(char), x, 0x1c); y; y = F(GP(char), y, 0x28)) {
                    if (hl->count >= hl->cap) goto done;
                    hl->data[hl->count++] = F(GP(char), y, 0x18);
                }
            }
        }
    done:
        fn_80239E04(F(GP(char), w, 0x34), hl);
        if (F(S32, w, 0x48)) {
            fn_80239CBC(F(GP(char), w, 0x34));
            F(S32, w, 0x48) = 0;
        }
        fn_80183B80(&rq, 2);
    }
    char* anim = F(GP(char), F(GP(char), w, 0x30), 0x174);
    if (anim) {
        if (F(U32, F(GP(char), w, 0), 0x40) & 2) {
            F(U16, F(GP(char), w, 0x30), 0x108) = F(U16, F(GP(char), o, 0x80), 0x108);
            fn_802B0D6C(F(GP(char), F(GP(char), w, 0x30), 0x174), 0, 1);
        } else {
            fn_802B0D6C(anim, frame, 1);
        }
    }
    return 1;
}
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x100,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x100,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x80,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x80,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4000,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4000,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4180,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4180,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0,a2+0x80=0x92700000,0x9270000c=1 PPC_AFTER=fn_8023BCCC:a3+0=0;fn_8023BCCC:a3+0x10=0;fn_8023BCCC:a3+0x20=0
// ppcdiff-run: PPC_RET=fn_80084CB0=1
