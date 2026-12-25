#include "port/types.h"
#include "math/vec.h"
struct Player { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; };
struct Vehicle { GP(Player) pl; char p4[0x100]; S32 f104; char p108[0x128]; Vec3f kick; };
extern "C" void fn_8014BCF0(Vehicle*);
extern "C" void CompleteJump(Vehicle* p)
{
    p->pl->vel += p->kick * p->pl->rot;
    p->f104 = 0;
    fn_8014BCF0(p);
}
