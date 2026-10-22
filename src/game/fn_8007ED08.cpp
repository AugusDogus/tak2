#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Clock { char pad[0x1c]; F32 frame; char pad2[4]; F32 now; };
struct Rng { S32 a, b; };
struct Xform { Vec3f pos; Mtx33 rot; };
struct Body { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void Push(Vec3f*, char*); virtual void w46(); virtual void w47(); virtual void w48(); virtual void w49(); virtual void w50(); virtual void w51(); virtual void w52(); virtual void w53(); virtual void w54(); virtual void w55(); virtual void w56(); virtual void w57(); virtual void w58(); virtual void w59(); virtual void w60(); virtual void w61(); virtual void w62(); virtual void w63(); virtual void w64(); virtual int Dead(); virtual void Hit(); };
extern "C" {
extern Clock lbl_803D525C;
extern Rng lbl_80405F88;
float fn_801CDFCC(Rng*, float, float);   // random float in [a, b)
void fn_80093CFC(char*);
void fn_8007FDD0(char*);
void fn_8020D3A0(Mtx33*, Vec3f*, int, int, int);   // orientation with an axis along dir; out a1=9
int fn_8020CD84(Mtx33*, Mtx33*);         // 3x3 transpose; out a2=9
void fn_801B05A4(char*);
}
static inline void MulM(Mtx33& r, const Mtx33& a, const Mtx33& b)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = a.m[i * 3 + 0] * b.m[j] + a.m[i * 3 + 1] * b.m[3 + j] + a.m[i * 3 + 2] * b.m[6 + j];
}

// Flying pest AI: during the spawn delay just keep pushing toward its spot (+0x350). With a
// living target (+0x3dc) chase it (aim at half its model height) and sting when within 2 units
// once per second; a dead target is released. Without one, wander around the owner (+0x374):
// every quarter second pick a random point near it in the owner's frame. Then face along the
// velocity, push toward the aim point and brake along the velocity (owns its literals).
extern "C" void fn_8007ED08(char* o)
{
    Clock* c = &lbl_803D525C;
    F(float, o, 0x35c) += c->frame;
    if (!(F(float, o, 0x364) + 0.75f <= c->now)) {
        ((Body*)o)->Push(&F(Vec3f, o, 0x350), o + 0x21c);
        return;
    }
    char* t = F(char*, o, 0x3dc);
    float push = 100.0f, brake = -50.0f;
    float lift;
    Vec3f d;
    if (t && !((Body*)t)->Dead()) {
        char* tt = F(char*, o, 0x3dc);
        Vec3f diff = F(Vec3f, tt, 0x34) - F(Vec3f, o, 0x34);
        d = diff;
        lift = F(float, F(char*, tt, 0x80), 0x5c) * 0.5f;
        if ((d * d).Ref().Sum() < 4.0f && F(float, o, 0x35c) > 1.0f) {
            ((Body*)t)->Hit();
            F(float, o, 0x35c) = 0.0f;
        }
    } else {
        if (t) fn_80093CFC(t);
        fn_8007FDD0(o);
        Vec3f diff = F(Vec3f, F(char*, o, 0x374), 0x34) - F(Vec3f, o, 0x34);
        d = diff;
        push = 50.0f;
        brake = -25.0f;
        lift = 3.0f;
        if (F(float, o, 0x35c) > 0.25f) {
            Vec3f r(0.0f, 0.0f, 0.0f);
            r.x = fn_801CDFCC(&lbl_80405F88, -7.5f, 7.5f);
            r.y = fn_801CDFCC(&lbl_80405F88, -2.0f, 0.0f);
            r.z = fn_801CDFCC(&lbl_80405F88, -1.0f, 5.0f);
            r = r * F(Mtx33, F(char*, o, 0x374), 0x40);
            d = d + r;
            F(Vec3f, o, 0x350) = d;
            F(float, o, 0x35c) = 0.0f;
        } else {
            d = F(Vec3f, o, 0x350);
        }
    }
    Vec3f v = F(Vec3f, o, 0x64);
    float len = v.Length();
    if (!IsZero(len, 1.0f)) {
        v *= 1.0f / len;
        Mtx33 look;
        fn_8020D3A0(&look, &v, 2, 1, 1);
        Mtx33 base = F(Mtx33, o, 0x228);
        Mtx33 bt;
        if (fn_8020CD84(&base, &bt)) base = bt;
        Mtx33 r;
        MulM(r, look, base);
        Mtx33 rt;
        rt.m[0] = r.m[0]; rt.m[1] = r.m[3]; rt.m[2] = r.m[6];
        rt.m[3] = r.m[1]; rt.m[4] = r.m[4]; rt.m[5] = r.m[7];
        rt.m[6] = r.m[2]; rt.m[7] = r.m[5]; rt.m[8] = r.m[8];
        Xform x;
        x.pos = F(Vec3f, o, 0x1ec);
        x.rot = rt;
        F(Xform, o, 0x1ec) = x;   // whole transform written back (position unchanged)
        fn_801B05A4(o);
    }
    d.y += lift;
    d.Normalize();
    Vec3f a = d * push;
    ((Body*)o)->Push(&a, o + 0x21c);
    Vec3f e = F(Vec3f, o, 0x64);
    e.Normalize();
    Vec3f b = e * brake;
    ((Body*)o)->Push(&b, o + 0x21c);
}
