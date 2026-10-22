#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
struct V3 { F32 x, y, z; };
struct Ids { U8 a; U8 b; U8 pad[6]; };
extern "C" {
extern char* lbl_8040513C;
extern U32 lbl_803C5E5C[2];          // type id: value, mask
extern const float lbl_80406F88;     // pi / 180
extern char lbl_8035F4DC[];
extern char lbl_803658E8[];          // "d_wallsplat"
int fn_802C1648(char*, V3*, V3*);    // out a2=3 a3=3
void fn_802C2FD8(char*, V3*, V3*, U8*, U8*);   // in a2=3 a3=3 out a4=1 a5=1
char* fn_80149DD0(void* t, int k, int b);
int fn_80172760(char*, char*);
int fn_801727C0(char*, char*);
void fn_80171310(V3* out, char* p, int);   // out a1=3
V3 fn_80171170(char* p);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)        // out a1=3
V3 fn_801711D0(char* p);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)        // out a1=3
int fn_802ABEEC(char*, int);
void fn_80177154(char*, float);
void fn_8017854C(char*, int, float);
void fn_801784C4(char*);
void fn_80177E74(char*, int, float);
void fn_8011512C(char*, const char*, float, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_801C0BD0(char*, char*, int, float, float);
void fn_80173DE4(char* p, V3* a, V3* b);   // in a2=3 a3=3
float fn_8018CF54(float);                  // sqrtf
float fn_8018D25C(float);                  // cosf
}
static inline float Fabs(float x)
{
    unsigned b = *(unsigned*)&x & 0x7fffffffu;
    return *(float*)&b;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline float Dot(float ax, float ay, float az, float bx, float by, float bz) { return Mulf(ax, bx) + Mulf(ay, by) + Mulf(az, bz); }
// Rider hits something (contact c): a fast, nearly head-on impact (within 40 degrees, speed over 10) throws the rider off
// against the surface ("d_wallsplat", snap to the contact, animation, bounce); otherwise, for a rough surface, the lateral
// speed is converted into a slide along the surface tangent.
extern "C" void fn_8016C574(char* o, U32* other, char* c)
{
    PORT_TEMP0(V3, P);
    PORT_TEMP0(V3, N);
    PORT_TEMP0(Ids, ids);
    PORT_TEMP0(V3, vel);
    if (!fn_802C1648(c, &P, &N))
        return;
    fn_802C2FD8(c, &P, &N, &ids.a, &ids.b);
    int id = (o == F(char*, c, 0x18)) ? ids.a : ids.b;
    char* surf = fn_80149DD0(lbl_8040513C, F(S32, o, 0x958), id);
    if (!fn_80172760(o, surf)) {
        if (fn_801727C0(o, surf))
            return;
    }
    if (fn_80172760(o, surf)) {
        F(F32, o, 0xa2c) = 0.0f;
        F(F32, o, 0xa18) = 0.0f;
    }
    char* b = F(char*, o, 0);
    float fx = F(F32, b, 0x40), fy = F(F32, b, 0x44), fz = F(F32, b, 0x48);
    fn_80171310(&vel, o, 0);
    float vx = vel.x, vy = vel.y, vz = vel.z;
    float speed;
    if (!OGe(Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz), 0.001f)) {
        vx = fx;
        vy = fy;
        vz = fz;
        speed = F(F32, o, 0xbec);
    } else {
        speed = fn_8018CF54(Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz));
        float inv = 1.0f / fn_8018CF54(Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz));
        vx = vx * inv;
        vy = vy * inv;
        vz = vz * inv;
    }
    char* ragdoll = o + 0xa5c;
    float ax = Mulf(vx, N.x), ay = Mulf(vy, N.y), az = Mulf(vz, N.z);
    float facing = ax + ay + az;
    float lim = -fn_8018D25C(lbl_80406F88 * 40.0f);
    if (!OGe(facing, lim) && !OLe(speed, 10.0f) && F(S32, o, 0xa60) == 0) {
        if ((other[0] & lbl_803C5E5C[1]) == lbl_803C5E5C[0])
            return;
        if ((U8)fn_802ABEEC(F(char*, F(char*, o, 0), 0x80), 0) == 6)
            return;
        fn_80171310(&vel, o, 0);
        float sp = fn_8018CF54(Mulf(vel.x, vel.x) + Mulf(vel.y, vel.y) + Mulf(vel.z, vel.z));
        float r = sp / F(F32, o, 0x9e8);
        if (!OLe(r, 1.0f))
            r = 1.0f;
        if (!OGe(r, 0.1f))
            r = 0.1f;
        fn_80177154(o, r * 4.0f);
        b = F(char*, o, 0);
        char* m = b + 0x40;
        float rx = P.x - F(F32, b, 0x34), ry = P.y - F(F32, b, 0x38), rz = P.z - F(F32, b, 0x3c);
        float lx = rx * F(F32, m, 0x00) + Mulf(ry, F(F32, m, 0x04)) + rz * F(F32, m, 0x08);
        float ly = rx * F(F32, m, 0x0c) + Mulf(ry, F(F32, m, 0x10)) + rz * F(F32, m, 0x14);
        float lz = rx * F(F32, m, 0x18) + Mulf(ry, F(F32, m, 0x1c)) + rz * F(F32, m, 0x20);
        fn_8017854C(ragdoll, F(S32, F(char*, o, 0), 0x330), 0.0f);
        fn_801784C4(ragdoll);
        fn_80177E74(ragdoll, 0, 0.0f);
        fn_80177E74(ragdoll, 1, 0.0f);
        fn_80177E74(ragdoll, 2, 0.0f);
        if (F(S32, o, 0xa08) != 0)
            fn_80177E74(ragdoll, 1, -85.0f);
        else
            fn_80177E74(ragdoll, 1, 85.0f);
        b = F(char*, o, 0);
        m = b + 0x40;
        float wx = lx * F(F32, m, 0x00) + Mulf(ly, F(F32, m, 0x0c)) + lz * F(F32, m, 0x18);
        float wy = lx * F(F32, m, 0x04) + Mulf(ly, F(F32, m, 0x10)) + lz * F(F32, m, 0x1c);
        float wz = lx * F(F32, m, 0x08) + Mulf(ly, F(F32, m, 0x14)) + lz * F(F32, m, 0x20);
        float nx_ = P.x - wx, ny_ = P.y - wy, nz_ = P.z - wz;
        F(F32, b, 0x34) = nx_;
        F(F32, b, 0x38) = ny_;
        F(F32, b, 0x3c) = nz_;
        float ox = Mulf(N.x, 0.01f), oy = Mulf(N.y, 0.01f), oz = Mulf(N.z, 0.01f);
        b = F(char*, o, 0);
        float qx = F(F32, b, 0x34) + ox, qy = F(F32, b, 0x38) + oy, qz = F(F32, b, 0x3c) + oz;
        F(F32, b, 0x34) = qx;
        F(F32, b, 0x38) = qy;
        F(F32, b, 0x3c) = qz;
        fn_8011512C(F(char*, o, 0), lbl_8035F4DC, Fabs(N.y), 0);
        fn_801187FC(F(char*, o, 0), 0x2500, 1, 0, 0, 1);
        fn_801C0BD0(lbl_803658E8, F(char*, o, 0), 0, 1.0f, 0.0f);
        PORT_TEMP0(V3, nn);
        PORT_TEMP0(V3, up);
        nn.x = -N.x;
        nn.y = -N.y;
        nn.z = -N.z;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        fn_80173DE4(o, &nn, &up);
        return;
    }
    if (F(S32, o, 0xa60) != 0)
        return;
    if (OLe(F(F32, surf, 4), 1.0f))
        return;
    volatile float ux = 0.0f, uy = 1.0f, uz = 0.0f;
    PORT_TEMP0(V3, W);
    fn_80171310(&W, o, 1);
    float sx = W.x, sy = W.y, sz = W.z;
    float sp = fn_8018CF54(Mulf(sx, sx) + Mulf(sy, sy) + Mulf(sz, sz));
    if (!OGe(sp, 0.001f)) {
        b = F(char*, o, 0);
        sx = F(F32, b, 0x40);
        sy = F(F32, b, 0x44);
        sz = F(F32, b, 0x48);
    } else {
        float inv = 1.0f / fn_8018CF54(Mulf(sx, sx) + Mulf(sy, sy) + Mulf(sz, sz));
        sx = sx * inv;
        sy = sy * inv;
        sz = sz * inv;
    }
    // tangent = (N x V) x N
    float c1x = N.y * sz - Mulf(sy, N.z);
    float c1y = sx * N.z - Mulf(N.x, sz);
    float c1z = N.x * sy - Mulf(sx, N.y);
    float tx = c1y * N.z - Mulf(N.y, c1z);
    float ty = N.x * c1z - Mulf(c1x, N.z);
    float tz = c1x * N.y - Mulf(N.x, c1y);
    float along = sp * Dot(tx, ty, tz, sx, sy, sz);
    PORT_TEMP0(V3, A);
    PORT_TEMP0(V3, B);
    W = fn_80171170(o);
    A.x = W.x;
    A.y = W.y;
    A.z = W.z;
    W = fn_801711D0(o);
    B.x = W.x;
    B.y = W.y;
    B.z = W.z;
    float ta = tx * A.x + Mulf(ty, A.y) + Mulf(tz, A.z);
    float tb = Mulf(tx, B.x) + Mulf(ty, B.y) + Mulf(tz, B.z);
    F(F32, o, 0xbec) = along * ta;
    F(F32, o, 0xbf4) = along * tb;
    if (F(S32, o, 0x954) == 0)
        return;
    float u0 = ux, u1 = uy, u2 = uz;
    float ua = Mulf(u0, A.x) + Mulf(u1, A.y) + Mulf(u2, A.z);
    F(F32, o, 0xbec) = F(F32, o, 0xbf0) * ua + F(F32, o, 0xbec);
    float ub = Mulf(u0, B.x) + Mulf(u1, B.y) + Mulf(u2, B.z);
    float nb = F(F32, o, 0xbf0) * ub + F(F32, o, 0xbf4);
    F(F32, o, 0xbf0) = 0.0f;
    F(F32, o, 0xbf4) = nb;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbf3f518e;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbe604d13;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3ee76d0d;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x3f000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbb9e8fe3;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0xbf341e1c;fn_80171310:a1+0=0x38d1b717;fn_802C1648:a3+4=0x3f387ae3;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0xbdb32563;fn_80171310:a1+8=0x40000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x3f2fde4f;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0x3bed5514;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0xbf1acddc;fn_80171310:a1+8=0x3951b717 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbed13245;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=1,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x3f000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0xbf447947;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0x3f5d7663;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0x3f34479d;fn_80171310:a1+8=0x00000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbe3e258b;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3ed52c71;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x3f000000,a1+0x954=0,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbf7e7ea0;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x40a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbf195d60;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x3ced4886;fn_80171310:a1+0=0x38d1b717;fn_802C1648:a3+4=0xbf51b368;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0x3f5b67ea;fn_80171310:a1+8=0x40000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x3f000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3ed55222;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3ef9ce4e;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbf573bdd;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x40a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0xbf480a09;fn_80171310:a1+0=0x38d1b717;fn_802C1648:a3+4=0xbcf24b1d;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0xbe78a27c;fn_80171310:a1+8=0x00000000 PPC_POKE=a1+0xa60=1,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0xbf1bb5a9;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0x3f2537a3;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0x3c6fdabd;fn_80171310:a1+8=0x00000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbee403d6;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbe873a9f;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0xbf39f4ad;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0x3e61dd8c;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0x3ebd7af2;fn_80171310:a1+8=0x40000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3f2bd444;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=6 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3f6f366f;fn_802C1648:a3+4=0x3e4ccccd;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0xbf4cea25;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3f267093;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x3f000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x3f5ccc3c;fn_80171310:a1+0=0x40400000;fn_802C1648:a3+4=0xbf3c14c3;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbeb150d2;fn_80171310:a1+8=0x00000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0xbe01e4ac;fn_80171310:a1+0=0x40400000;fn_802C1648:a3+4=0x3ebf06fe;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0x3ef2fcb7;fn_80171310:a1+8=0x40000000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=1,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=1,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x3c578d99;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0x3f13e0cc;fn_80171310:a1+4=0x3f800000;fn_802C1648:a3+8=0x3cc24042;fn_80171310:a1+8=0x00000000 PPC_POKE=a1+0xa60=1,0x803C5E5C=5,0x803C5E60=0xff,a2+0=5,0x92600004=0x3f000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x3c58699f;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0xbed0ce65;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbe7fd36b;fn_80171310:a1+8=0x3951b717 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=1,fn_80172760=1,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x3f79ccc9;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=1,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_RET=fn_802C1648=0,fn_80172760=0,fn_801727C0=0,fn_80149DD0=0x92600000,fn_802ABEEC=1 PPC_AFTER=fn_802C1648:a3+0=0x00000000;fn_80171310:a1+0=0x00000000;fn_802C1648:a3+4=0x00000000;fn_80171310:a1+4=0x00000000;fn_802C1648:a3+8=0xbf800000;fn_80171310:a1+8=0x41a00000 PPC_POKE=a1+0xa60=0,0x803C5E5C=5,0x803C5E60=0xff,a2+0=6,0x92600004=0x40000000,a1+0x954=0,a1+0xa08=0,a1+0=0x92610000,0x92610080=0x92620000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_SEEDSTUB=1 PPC_RET=fn_802C1648=1 PPC_POKE=a3+0x18=0x92500000
