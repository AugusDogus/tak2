// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f fn_803088F8(char* self, char* o) { if (!PORT_F(S32, o, 0xc)) return *PORT_F(GP(Vec3f), o, 4); Vec3f r = *(Vec3f*)(o + 0x10) * *PORT_F(GP(Mtx33), o, 8) + *PORT_F(GP(Vec3f), o, 4); return r; }
