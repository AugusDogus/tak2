// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
char* fn_8016AB04(char*);                // paired node of a path node
}
struct Node { char pad[0x14]; VS1(a) virtual Vec3f At(float t); };
// Equivalent only: 0.5 (lbl_803656DC) is a literal shared with fn_8016AA0C/fn_8016AB04, so this unit cannot own the pool.
// Point halfway between a path node's position at t and that of its paired node.
extern "C" Vec3f fn_8016ABE8(char* o, float t)
{
    char* other = fn_8016AB04(o);
    Vec3f a, b, r;
    a = ((Node*)o)->At(t);
    b = ((Node*)other)->At(t);
    r = a + (b - a) * 0.5f;
    return r;
}
