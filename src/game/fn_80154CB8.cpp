// ppcdiff: vfill=3 vstk=0   (virtual calls returning Vec3f: the stub fills the return slot; slot contents before the call differ by layout)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803641C8[];              // marker effect
void fn_8026BB30(void*, int);
void fn_8028D774(const char*, Vec3f*, Vec3f*, int, int, int, float, float, float, float, int, int, int, int);
void fn_801BDB48(void*, int, float);     // in a1=3
}
struct Rail {
    char pad[0x14];
    VS1(a)
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
    virtual float Nearest(Vec3f* p);     // +0x20
    VS5(b)
    virtual void Slot9(float);           // +0x50
};
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Tangent with x and z exchanged, as the marker effect wants it.
static inline void Mark(Rail* rail, float t, Vec3f* at, Vec3f* dir)
{
    *dir = rail->Tangent(t);
    float x = dir->x, z = dir->z;
    dir->x = z;
    dir->z = x;
    fn_8028D774(lbl_803641C8, at, dir, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
}
// Rail approach: drops markers on the rail (s+0) at the point nearest the player (s+8) and 2 units either side, and
// tells on which side of the rail's forward direction the player stands: returns 1 when (near - player) x
// (ahead - player) points down or is flat (also when there is no rail).
extern "C" S32 fn_80154CB8(char* s)
{
    if (F(GP(Rail), s, 0) == 0)
        return 1;
    fn_8026BB30(F(GP(void), s, 0), 0);
    char* pl = F(GP(char), s, 8);
    PORT_TEMP(Vec3f, P)(F(F32, pl, 0x34), F(F32, pl, 0x38), F(F32, pl, 0x3c));
    float t = F(GP(Rail), s, 0)->Nearest(&P);
    P = F(GP(Rail), s, 0)->Point(t);
    pl = F(GP(char), s, 8);
    float d1x = P.x - F(F32, pl, 0x34), d1y = P.y - F(F32, pl, 0x38), d1z = P.z - F(F32, pl, 0x3c);
    float ta = t + 2.0f, tb = t - 2.0f;
    PORT_TEMP0(Vec3f, Q);
    Q = F(GP(Rail), s, 0)->Point(ta);
    pl = F(GP(char), s, 8);
    float d2x = Q.x - F(F32, pl, 0x34), d2y = Q.y - F(F32, pl, 0x38), d2z = Q.z - F(F32, pl, 0x3c);
    PORT_TEMP0(Vec3f, T0);
    Mark(F(GP(Rail), s, 0), t, &P, &T0);
    PORT_TEMP0(Vec3f, T1);
    Mark(F(GP(Rail), s, 0), ta, &Q, &T1);
    PORT_TEMP0(Vec3f, R);
    R = F(GP(Rail), s, 0)->Point(tb);
    PORT_TEMP0(Vec3f, T2);
    Mark(F(GP(Rail), s, 0), tb, &R, &T2);
    F(GP(Rail), s, 0)->Slot9(0.25f);
    fn_801BDB48(&P, 6, 0.2f);
    fn_801BDB48(&Q, 6, 0.2f);
    fn_801BDB48(&R, 6, 0.2f);
    float cy = d2x * d1z - Mulf(d1x, d2z);
    return OLe(cy, 0.0f) ? 1 : 0;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+8=0x92610000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+8=0x92610000,0x92610034=0x3f800000,0x92610038=0x40000000,0x9261003c=0xc0400000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+8=0x92610000,0x92610034=0xc0800000,0x92610038=0x40000000,0x9261003c=0x40400000
