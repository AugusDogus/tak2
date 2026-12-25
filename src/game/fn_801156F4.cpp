#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000 PPC_RETFSEQ=fn_802AB6B8=1.0/2.0/3.0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x80=0x92000000 PPC_RETFSEQ=fn_802AB6B8=0.5/-1.0/2.0
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);          // pop a float argument of the script call
}
struct Player { char pad[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x1c]; GP(char) args; char pad84[0x14c]; Vec3f target; };
// Script "target offset" on the player: pops a vector (x, y, z) into +0x1d0, rotates it into the player's frame
// (+0x40) and adds the position (+0x34).
static inline void Pop(Player* o, void* args, Vec3f& t) { t.z = fn_802AB6B8(o->args, args); t.y = fn_802AB6B8(o->args, args); t.x = fn_802AB6B8(o->args, args); }
extern "C" void fn_801156F4(Player* o, void* args)
{
    Pop(o, args, o->target);
    o->target = o->target * o->rot;
    o->target += o->pos;
}
