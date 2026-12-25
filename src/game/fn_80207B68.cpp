#include "port/types.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId kClass_Simple[];
char* fn_80250C08(void* o);
void CSimple_UpdateCollisionMask(void* o);
}
static inline bool IsType(char* o, TypeId* t) { return (PORT_F(U32, o, 0) & t->mask) == t->value; }
// Activates the object (+0x250) unless it is held (+0x24c).
static inline void Activate(char* o)
{
    if (!PORT_F(S32, o, 0x24c)) {
        PORT_F(S32, o, 0x250) = 1;
        CSimple_UpdateCollisionMask(o);
    }
}
// Activates the object when its target is not of the marked kind (or, for the marked kind, when the target is already active).
extern "C" void fn_80207B68(char* o)
{
    char* r = fn_80250C08(o);
    if (r) {
        if (!IsType(r, kClass_Simple)) Activate(o);
        else if (PORT_F(S32, r, 0x250)) Activate(o);
    }
}
