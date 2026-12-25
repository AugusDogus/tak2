#include "port/types.h"
extern "C" { extern const F32 lbl_8038A368[]; int fn_8029F578(int a, int b, int c, int d, int e, int f, char* g); }
struct O { char pad[0x2c]; F32 f; S32 p30; S32 p34; char pad2[0x50]; char b88, b89, b8a, b8b, b8c, b8d, b8e, b8f; char pad3[3]; char b93; char pad4[3]; char b97; };
extern "C" void LensFlareElement__HideEffect(O* o) {
    float z = lbl_8038A368[0];
    o->f = z;
    o->b97 = 0;
    o->b93 = 0;
    o->b8f = 0;
    o->b8b = 0;
    fn_8029F578(o->p34, 0x44, 0x8000, 0x123, 0, 0, (char*)o + 0x88);
}
