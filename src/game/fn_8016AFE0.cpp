// ppcdiff: vfill=3 vstk=0   (virtual call returning Vec3f: the stub fills the return slot)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
extern char lbl_80351D50[];              // "TheRightWay"
void* fn_8026C034(void);                 // path manager
int fn_8026C1CC(void*, const char*);
void* fn_8026C3A4(void*, const char*, int);
float fn_8018CF54(float);                // sqrt
float fn_8018D25C(float);                // cos
}
struct Path { char pad[0x14]; VS2(a) virtual Vec3f Tangent(float t); virtual float Nearest(Vec3f* p); };   // +0x18, +0x20
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Float (raft) contact test: +1 when the travel direction `vel` leaves the surface (normal `nrm`) by more than the
// limit, else -1. The limit is 0 without the guide path, cos 120 / cos 60 degrees depending on whether the normal
// points along or against the path's direction at `pos`. The vertical part of the velocity only counts when it has
// the same sign as the normal's.
extern "C" float fn_8016AFE0(Vec3f* vel, Vec3f* nrm, Vec3f* pos)
{
    float lim = 0.0f;
    void* mgr = fn_8026C034();
    Path* path = (Path*)fn_8026C3A4(mgr, lbl_80351D50, fn_8026C1CC(fn_8026C034(), lbl_80351D50));
    if (path != 0) {
        PORT_TEMP(Vec3f, P)(pos->x, pos->y, pos->z);
        float t = path->Nearest(&P);
        Vec3f T = path->Tangent(t);
        float dot = Mulf(nrm->x, T.x) + Mulf(nrm->y, T.y) + Mulf(nrm->z, T.z);
        if (!OLt(dot, 0.0f))
            lim = fn_8018D25C(lbl_80406F88 * 120.0f);
        else
            lim = fn_8018D25C(lbl_80406F88 * 60.0f);
    }
    float vx = vel->x, vy = vel->y, vz = vel->z;
    float ny = nrm->y;
    bool keep;
    if (vy == 0.0f || ny == 0.0f) {
        keep = true;
    } else if (!OGe(vy, 0.0f) && !OGe(ny, 0.0f)) {
        keep = true;
    } else {
        keep = false;
        if (!OLe(vy, 0.0f))
            keep = OGt(ny, 0.0f);
    }
    if (!keep)
        vy = 0.0f;
    if (Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz) == 0.0f) {
        vx = vel->x;
        vy = vel->y;
        vz = vel->z;
    }
    float inv = 1.0f / fn_8018CF54(Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz));
    float dot = Mulf(Mulf(vx, inv), nrm->x) + Mulf(Mulf(vy, inv), nrm->y) + Mulf(Mulf(vz, inv), nrm->z);
    return OGe(dot, lim) ? 1.0f : -1.0f;
}
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3ffa0bf3,a1+4=0x3f800000,a1+8=0x00000000,a2+0=0xbf46d6b1,a2+4=0x00000000,a2+8=0x3f703a2e,a3+0=0x405ea61d,a3+4=0xc069ab2c,a3+8=0x407232e5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0xbf800000,a1+8=0x00000000,a2+0=0xbeb28325,a2+4=0x00000000,a2+8=0xbee8d217,a3+0=0x40896661,a3+4=0xc0069226,a3+8=0x409b39c1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbfdfcec6,a1+4=0x3f800000,a1+8=0xbfcdab2f,a2+0=0x3f243584,a2+4=0x3f333333,a2+8=0xbefe958d,a3+0=0x40279153,a3+4=0x3f426efd,a3+8=0x40415ac5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbff9ecad,a1+4=0x00000000,a1+8=0x00000000,a2+0=0x3f1d3a32,a2+4=0xbf333333,a2+8=0x3ea71b0c,a3+0=0xc08b1205,a3+4=0xc09ed53c,a3+8=0xc04cbba7
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x40000000,a1+8=0x3ff451b1,a2+0=0xbf088b4f,a2+4=0x3f333333,a2+8=0xbefac190,a3+0=0xbe813d16,a3+4=0xc0605093,a3+8=0x3f482cbd
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3f79eb17,a1+4=0xbf800000,a1+8=0x00000000,a2+0=0x3c89124c,a2+4=0xbf333333,a2+8=0xbeb5bea1,a3+0=0xbffa0b21,a3+4=0xbfbeb404,a3+8=0x3f1efaac
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x40000000,a1+8=0xbf868a5c,a2+0=0xbef699ed,a2+4=0x00000000,a2+8=0x3f2a7d5c,a3+0=0xc08a8939,a3+4=0xbe6671ae,a3+8=0xc0969a26
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbf7130f8,a1+4=0x40000000,a1+8=0x00000000,a2+0=0x3db8fe4a,a2+4=0x3f333333,a2+8=0xbf5539a9,a3+0=0x401cf0e7,a3+4=0x407e7c6b,a3+8=0xc08dab0a
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbfc5b59e,a1+4=0x3f800000,a1+8=0x00000000,a2+0=0xbf42226d,a2+4=0x3f333333,a2+8=0x3f13fa0d,a3+0=0xc02e4c61,a3+4=0x408182fa,a3+8=0x3f9b380d
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3fdb3754,a1+4=0x00000000,a1+8=0x00000000,a2+0=0x3e7ef3ca,a2+4=0xbf333333,a2+8=0x3ee1397e,a3+0=0xc097490b,a3+4=0x3f4803f0,a3+8=0xbf35031a
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbfb5c18c,a1+4=0x3f800000,a1+8=0x00000000,a2+0=0xbd651721,a2+4=0x3f333333,a2+8=0x3ef70708,a3+0=0xc04ec360,a3+4=0xbf0ec491,a3+8=0x3f29f07d
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0xbf800000,a1+8=0x00000000,a2+0=0xbe6f50eb,a2+4=0xbf333333,a2+8=0x3f5b7b2c,a3+0=0x3fc6b559,a3+4=0x406ad402,a3+8=0x4034edce
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbfea2533,a1+4=0x3f800000,a1+8=0x00000000,a2+0=0x3f050eee,a2+4=0x00000000,a2+8=0x3f6248c6,a3+0=0x405cfdea,a3+4=0xbfbaa6e6,a3+8=0xc081dd06
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3fbf5217,a1+4=0x40000000,a1+8=0x00000000,a2+0=0x3f3b913d,a2+4=0x00000000,a2+8=0x3e63650a,a3+0=0xc02dbf80,a3+4=0xc04068b3,a3+8=0xbfb203fe
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x00000000,a1+8=0x3e9fa6e7,a2+0=0xbf4460f4,a2+4=0x00000000,a2+8=0xbf2836fc,a3+0=0x4031d1fd,a3+4=0xbffcfeea,a3+8=0x408ddcd6
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3fc8d3c3,a1+4=0x40000000,a1+8=0x00000000,a2+0=0x3dab05a2,a2+4=0x00000000,a2+8=0xbe82dc30,a3+0=0xbf3f459c,a3+4=0x400fd387,a3+8=0x3f8fae4c
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3f9af0ac,a1+4=0x00000000,a1+8=0x00000000,a2+0=0xbe845e31,a2+4=0xbf333333,a2+8=0x3e62f90f,a3+0=0xbf86545d,a3+4=0xbf518a48,a3+8=0x40402019
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbfaf39f5,a1+4=0xbf800000,a1+8=0x3eceb57c,a2+0=0x3e980044,a2+4=0x3f333333,a2+8=0x3f43c099,a3+0=0xc0382213,a3+4=0x4088bc40,a3+8=0xbe1badb1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x00000000,a1+8=0x3fe4a220,a2+0=0x3efbc53f,a2+4=0x3f333333,a2+8=0xbf3b121d,a3+0=0x3ffc7eaf,a3+4=0x4077be08,a3+8=0x406db77f
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3fdf00d2,a1+4=0x3f800000,a1+8=0xbf06def3,a2+0=0x3e449fa8,a2+4=0x3f333333,a2+8=0x3f1cf300,a3+0=0x3f127985,a3+4=0xc02f8c5d,a3+8=0x408730e7
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbf93ab7b,a1+4=0x40000000,a1+8=0x00000000,a2+0=0x3eddeb73,a2+4=0xbf333333,a2+8=0xbe12fe5d,a3+0=0x3f98686f,a3+4=0xbf1780a6,a3+8=0xc03f2c7f
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbf883c79,a1+4=0xbf800000,a1+8=0xbe6e9f79,a2+0=0xbf0520fa,a2+4=0xbf333333,a2+8=0x3f3e039c,a3+0=0x4086a610,a3+4=0x403be687,a3+8=0xbf82efcf
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3faa556d,a1+4=0x40000000,a1+8=0xbf63c31f,a2+0=0x3d0bc114,a2+4=0x3f333333,a2+8=0x3f4b9199,a3+0=0x3d759062,a3+4=0xc08373ef,a3+8=0xc00ed066
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x40000000,a1+8=0x00000000,a2+0=0x3d61d870,a2+4=0x00000000,a2+8=0xbf6c4afd,a3+0=0xbf844027,a3+4=0xc040b366,a3+8=0x3fcc17ef
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbfe3991e,a1+4=0x3f800000,a1+8=0xbfed3d07,a2+0=0x3f7c30ba,a2+4=0x3f333333,a2+8=0x3da5ce46,a3+0=0xc04ff0fa,a3+4=0xc0892662,a3+8=0xc05a97db
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3f8c304c,a1+4=0xbf800000,a1+8=0x00000000,a2+0=0x3f2055b3,a2+4=0x00000000,a2+8=0xbf798c7d,a3+0=0x3f193b01,a3+4=0xc0604d82,a3+8=0xc0802e83
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0xbf800000,a1+8=0x3f0cabc7,a2+0=0xbd43cd12,a2+4=0x3f333333,a2+8=0xbf67a45a,a3+0=0x403b7403,a3+4=0xc03cf73f,a3+8=0xc0959cce
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0xbf800000,a1+8=0x3e891c49,a2+0=0x3e63793e,a2+4=0x00000000,a2+8=0x3d896f71,a3+0=0xc0132b11,a3+4=0x3ff1304f,a3+8=0xbfbf74b9
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0xbf800000,a1+8=0x00000000,a2+0=0xbf608b21,a2+4=0x3f333333,a2+8=0xbed07287,a3+0=0xc003e7e8,a3+4=0x408a0181,a3+8=0x3e4a66b8
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3fabd259,a1+4=0x00000000,a1+8=0x00000000,a2+0=0x3f4ef25e,a2+4=0xbf333333,a2+8=0x3f4273bb,a3+0=0xbf902025,a3+4=0x4005315d,a3+8=0x3dff0533
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0xbf800000,a1+8=0xbfdab255,a2+0=0xbf4ad919,a2+4=0xbf333333,a2+8=0xbea2f81a,a3+0=0x40586a49,a3+4=0x3f0a5724,a3+8=0x40991dc7
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3f6bc515,a1+4=0xbf800000,a1+8=0xbed79b58,a2+0=0x3f3e36cb,a2+4=0x00000000,a2+8=0xbee3d150,a3+0=0xc073c476,a3+4=0xc08f9373,a3+8=0x4050bbe5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbf8e0234,a1+4=0x3f800000,a1+8=0x00000000,a2+0=0xbd8220f4,a2+4=0x3f333333,a2+8=0xbf77b0cf,a3+0=0x3fc7eecb,a3+4=0x408e4e11,a3+8=0xbf8b471e
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x40000000,a1+8=0x3ff7d866,a2+0=0xbf58a378,a2+4=0x3f333333,a2+8=0xbe799923,a3+0=0x3fbda785,a3+4=0x405f9bc6,a3+8=0xc09d531f
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3e20b92e,a1+4=0x3f800000,a1+8=0x3f4e60d8,a2+0=0x3ed98662,a2+4=0x00000000,a2+8=0x3eaccc7d,a3+0=0x4080ca72,a3+4=0xc0815d86,a3+8=0x3fae8186
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x3f4028c8,a1+4=0x40000000,a1+8=0x3e9e85c7,a2+0=0xbd49ad5b,a2+4=0x00000000,a2+8=0xbf0365f1,a3+0=0x401e6613,a3+4=0x3facfdba,a3+8=0xbf33b6b6
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x40000000,a1+8=0x00000000,a2+0=0xbef56122,a2+4=0xbf333333,a2+8=0x3e0af022,a3+0=0x409f9cbd,a3+4=0xc0334796,a3+8=0xbfcd86b5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbf77d567,a1+4=0xbf800000,a1+8=0x3f2c4afe,a2+0=0xbe40e681,a2+4=0x00000000,a2+8=0x3f278911,a3+0=0xbe3e2b55,a3+4=0xc081a3be,a3+8=0x4003074e
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0x00000000,a1+4=0x40000000,a1+8=0x3fb029f2,a2+0=0xbeac7d4c,a2+4=0x3f333333,a2+8=0x3ef2b396,a3+0=0x40929540,a3+4=0x4081c9c0,a3+8=0xbf83f80f
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_8026C3A4=0 PPC_ARGS=a1=0x92500000,a2=0x92510000,a3=0x92520000 PPC_POKE=a1+0=0xbe665262,a1+4=0x3f800000,a1+8=0x00000000,a2+0=0x3e8fc5af,a2+4=0x3f333333,a2+8=0xbf3db17b,a3+0=0x3e0b47ed,a3+4=0x4037e194,a3+8=0x3f023279
