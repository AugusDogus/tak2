#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void*, void*);          // pop a float argument of the script call
}
struct Player { char pad[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x1c]; GP(char) args; char pad84[0x14c]; Vec3f target; };
// Script "target offset" on the player: pops a vector (x, y, z) into +0x1d0, rotates it into the player's frame
// (+0x40) and adds the position (+0x34).
static inline void Pop(Player* o, void* args, Vec3f& t) { t.z = ts_PopFloat(o->args, args); t.y = ts_PopFloat(o->args, args); t.x = ts_PopFloat(o->args, args); }
extern "C" void SetCamTarget(Player* o, void* args)
{
    Pop(o, args, o->target);
    o->target = o->target * o->rot;
    o->target += o->pos;
}
