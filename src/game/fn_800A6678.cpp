#include "port/types.h"
extern "C" char lbl_8035A878[];
struct Obj {
    char p0[0x524];
    GP(char) items[5];
    S32 count;   // 0x538
};
extern "C" void DebugPrintf(const char*, ...);
extern "C" void fn_80207B1C(Obj*, char*);
// Removes o from the owner's list, then hands it to the base class.
extern "C" void fn_800A6678(Obj* p, char* o)
{
    int i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i] == o) {
            DebugPrintf(lbl_8035A878, PORT_F(GP(char), o, 0x80) + 0xd0, p->count - 1);
            break;
        }
    }
    if (i < p->count) {
        for (; i < p->count - 1; i++) p->items[i] = p->items[i + 1];
        p->count--;
    }
    fn_80207B1C(p, o);
}
