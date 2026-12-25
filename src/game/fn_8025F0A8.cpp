#include "port/types.h"
struct It { char d[0x24];
    virtual void A();
};
struct O { char pad[0xc]; S32 count; GP(It) items[1]; };
extern "C" void SoundDriver__UpdateLevelScopes(O* o)
{
    for (int i = 0; i < o->count; i++) o->items[i]->A();
}
