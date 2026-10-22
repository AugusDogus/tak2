#include "port/types.h"
extern "C" { extern char lbl_803810E8[]; void fn_8023DE0C(void* p, void* o); void fn_802465F0(void* p); }
extern "C" char* fn_80253A80(char* o) {
    *(GP(char)*)o = lbl_803810E8;
    int z = 0;
    *(S32*)(o + 8) = 0x40;
    *(S32*)(o + 4) = z;
    *(S32*)(o + 0xc) = z;
    *(S32*)(o + 0x10) = z;
    fn_8023DE0C(o + 0x14, o);
    fn_8023DE0C(o + 0x20, o);
    fn_8023DE0C(o + 0x2c, o);
    fn_8023DE0C(o + 0x38, o);
    fn_8023DE0C(o + 0x44, o);
    fn_8023DE0C(o + 0x50, o);
    fn_8023DE0C(o + 0x5c, o);
    fn_8023DE0C(o + 0x68, o);
    fn_8023DE0C(o + 0x74, o);
    fn_802465F0(o + 0x80);
    return o;
}
