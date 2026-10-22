#include "port/types.h"
struct Mgr { char pad[0x10]; GP(char) used; char pad14[0x38 - 0x14]; U16 key; };
extern "C" {
extern Mgr lbl_803D6D58;
char* fn_802733C0(char*);                // first match from list head
}
// Start iterating the groups for key.
extern "C" char* fn_8027342C(unsigned short key)
{
    Mgr* m = &lbl_803D6D58;
    m->key = key;
    return fn_802733C0(m->used);
}
