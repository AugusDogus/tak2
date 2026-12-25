#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92000000,a1+0=0x92100000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xf0=0x92000000,a1+0=0x92100000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0xf0=0x92000000,a1+0=0x92100000
#include "math/vec.h"
#include "game/vtab.h"
struct Player { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; };
struct Vehicle { char pad[4]; VS1(a) virtual void Refresh(); };
struct Board {
    GP(Player) pl;
    char p4[0xec];
    GP(Vehicle) vehicle;
    char pf4[0x10];
    S32 f104;
    char p108[0x134];
    S32 f23c;
    char p240[4];
    F32 speed;
    F32 f248;
};
extern "C" {
void fn_8015124C(char*, char*);                      // copy transform
void fn_8010F194(Player*, void*);                    // bind the path to the player
void fn_8010F210(Player*, F32*, F32*);               // out a2=1 a3=1   stick
void fn_8014B714(Board* s, float sx, float sy);      // steer from the stick
void fn_801187FC(Player*, int, int, int, int, int);  // set the move mode
void fn_8014C078(Board* p);                          // speed update
}
// Column form: the vector in the frame of the matrix rows.
static inline Vec3f ToLocal(const Mtx33& m, const Vec3f& v)
{
    return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                 v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                 v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
}
// Start of the board ride: copies the vehicle's (+0xf0) seat transform, refreshes it, binds the path, clears the
// ride state and keeps the player's forward speed (+0x244, velocity in the player's frame), steers from the
// stick, clears the vehicle's +0x56c, sets move mode 0x600 and updates the speed.
static inline float Z(const Vec3f& v) { return v.z; }
extern "C" void fn_8014B4A4(Board* c)
{
    fn_8015124C((char*)(Vehicle*)c->vehicle + 8, (char*)(Vehicle*)c->vehicle + 0x88);
    c->vehicle->Refresh();
    fn_8010F194(c->pl, (char*)c + 8);
    c->f104 = 0;
    c->f23c = 0;
    c->f248 = 0.0f;
    c->speed = Z(ToLocal(c->pl->rot, c->pl->vel));
    F32 sx, sy;
    fn_8010F210(c->pl, &sx, &sy);
    fn_8014B714(c, sx, sy);
    PORT_F(F32, (Vehicle*)c->vehicle, 0x56c) = 0.0f;
    fn_801187FC(c->pl, 0x600, 1, 1, 0, 1);
    fn_8014C078(c);
}
