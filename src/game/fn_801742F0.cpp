// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias self, the player and the sample arrays; the steered runs cover the paths
#include "port/types.h"
#include "math/vec.h"
struct M33 : Mtx33 {
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    M33 rot;                             // +0x40
};
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded;                        // +0x954
    char pad958[0x968 - 0x958];
    S32 crash;                           // +0x968
    char pad96c[0xbec - 0x96c];
    Vec3f speed;                         // +0xbec
    Vec3f normals[7];                    // +0xbf8
    Vec3f points[7];                     // +0xc4c
    F32 dist[7];                         // +0xca0
    Vec3f normal, up, dir;               // +0xcbc
};
struct HitRec {
    S32 obj, sub;
    Vec3f pos, nrm;                      // +8
    S16 mat;
    U8 surf;                             // +0x22
    char rest[0x44 - 0x24];
    HitRec() { sub = 0; }
};
extern "C" {
extern GP(char) lbl_8040513C;
extern Vec3f lbl_803BF7AC;              // sum of the normals
extern S32 lbl_80405BB0;                // its initialisation guard
int fn_80171538(Ride*, Vec3f*, Vec3f*, HitRec*, F32*, int);   // out a4=18 a5=1   (ground probe)
Vec3f fn_80171310(Ride*, int);           // out a1=3
const char* fn_80149DAC(char*, int);     // name of a surface
int fn_80190C20(const char*, const char*);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Board ride: ground probes under the board. Seven short two-sided probes in a row along the direction of travel, from
// the nose to the tail (distances +0xca0, normals +0xbf8, points +0xc4c); the ground normal +0xcbc is the average over
// the probes behind the third that hit. +0x968 is set when a probe finds a "crash" surface.
extern "C" void fn_801742F0(Ride* s)
{
    int n = 0;
    Vec3f dir, pos, up, vel;
    PORT_TEMP0(HitRec, rec);
    float unused[6];                     // never used, but it takes room in the frame
    if (!lbl_80405BB0) lbl_80405BB0 = 1;
    dir = s->player->rot.Right();
    up = s->player->rot.Up();
    pos = s->player->rot.Fwd();
    Zero(lbl_803BF7AC);
    int air = !s->grounded;
    up = s->player->rot.Up();
    vel = fn_80171310(s, 0);
    dir = s->speed;
    SetZ(dir, 0.0f);
    dir = dir * s->player->rot;
    if (air) SetY(dir, 0.0f);
    if (LenSq(dir) == 0.0f) dir = s->player->rot.Right();
    dir = -dir;
    NormFast(dir);
    s->dir = dir;
    s->up = up;
    s->crash = 0;
    dir = dir * 0.2f;
    pos = s->player->pos - dir * 3.0f;
    int i;
    for (i = 0; i < 7; i++) {
        PORT_TEMP0(F32, depth);
        int hit;
        {
            PORT_TEMP(Vec3f, at)(pos);
            PORT_TEMP(Vec3f, d)(up);
            hit = fn_80171538(s, &at, &d, &rec, &depth, 0);
        }
        if (hit) {
            s->normals[i] = rec.nrm;
            s->dist[i] = depth;
            s->points[i] = rec.pos;
            const char* name = fn_80149DAC(lbl_8040513C, rec.surf);
            if (name && !fn_80190C20(name, "crash")) s->crash = 1;
        } else {
            s->dist[i] = 5000.0f;
        }
        pos += dir;
    }
    Zero(lbl_803BF7AC);
    n = 0;
    for (i = 0; i < 7; i++) {
        if (i > 2 && !(s->dist[i] >= 5000.0f)) {
            n++;
            lbl_803BF7AC += s->normals[i];
        }
        pos += dir;
    }
    if (n > 0) {
        s->normal = lbl_803BF7AC;
        s->normal *= 1.0f / (float)n;
        NormFast(s->normal);
    }
}
