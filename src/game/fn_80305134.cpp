#include "port/types.h"
extern "C" GP(char) gWater;
extern "C" char* Water__FindPoolByNumber(char*, int);
extern "C" U16 fn_802B7F44(char*, U16);
extern "C" void fn_803042FC(char*);
struct S { char pad[0x44]; U16 id; char pad2[6]; GP(char) o; };
extern "C" void fn_80305134(S* p, char* o) { p->o = o; char* r = Water__FindPoolByNumber(gWater, PORT_F(S32, o, 8)); if (r) p->id = fn_802B7F44(PORT_F(GP(char), r, 0x48), p->id); fn_803042FC((char*)p); }
