#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,a1+0=0x92100000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xf0=0x92000000,a1+0=0x92100000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0xf0=0x92000000,a1+0=0x92100000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_8015124C(char*, char*);                      // copy transform
void fn_8010F194(void*, void*);                      // bind the path to the player
void fn_8010F210(char*, F32*, F32*);             // out a2=1 a3=1   stick
void fn_8014B714(char* s, float sx, float sy);       // steer from the stick
void fn_801187FC(char*, int, int, int, int, int);    // set the move mode
void fn_8014C078(char* p);                           // speed update
}
struct Vehicle { char pad[4]; VS1(a) virtual void Refresh(); };
// Column form: the vector in the frame of the matrix rows.
static inline Vec3f ToLocal(const Mtx33& m, const Vec3f& v)
{
    return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                 v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                 v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
}
// Equivalent (69%): the original computes the z component of the local velocity first, then x and y; literal pool 0x80363B98 is private.
// Start of the board ride: copies the vehicle's (+0xf0) seat transform, refreshes it, binds the path, clears the
// ride state and keeps the player's forward speed (+0x244, velocity in the player's frame), steers from the
// stick, clears the vehicle's +0x56c, sets move mode 0x600 and updates the speed.
extern "C" void fn_8014B4A4(char* c)
{
    fn_8015124C(F(GP(char), c, 0xf0) + 8, F(GP(char), c, 0xf0) + 0x88);
    F(GP(Vehicle), c, 0xf0)->Refresh();
    fn_8010F194(F(GP(char), c, 0), c + 8);
    char* pl = F(GP(char), c, 0);
    F(S32, c, 0x104) = 0;
    F(S32, c, 0x23c) = 0;
    F(F32, c, 0x248) = 0.0f;
    Vec3f lv = ToLocal(F(Mtx33, pl, 0x40), F(Vec3f, pl, 0x64));
    F(F32, c, 0x244) = lv.z;
    float sx;
    float sy;
    fn_8010F210(pl, &sx, &sy);
    fn_8014B714(c, sx, sy);
    F(F32, F(GP(char), c, 0xf0), 0x56c) = 0.0f;
    fn_801187FC(F(GP(char), c, 0), 0x600, 1, 1, 0, 1);
    fn_8014C078(c);
}
