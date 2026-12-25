// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" int fn_801C0BD0(const char*, char*, float, float, int);
extern "C" int fn_8028D774(const char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801784C4(char*); extern "C" void fn_802D3300(char*, int, int, int, int); extern "C" void fn_802D2A60(char*);
extern "C" void fn_80177154(char* p) {
    PORT_F(F32, p, 0xa18) = 0.0f;
    if (!(PORT_F(F32, p, 0xa28) >= 0.0f)) PORT_F(F32, p, 0xa28) = 0.0f;
    if (PORT_F(S32, p, 0x964))
        fn_801C0BD0("wipeout_rocks", PORT_F(GP(char), p, 0), 1.0f, 0.0f, 0);
    else {
        fn_801C0BD0("wipeout_snow", PORT_F(GP(char), p, 0), 1.0f, 0.0f, 0);
        fn_8028D774("SB_Snow_Burst", PORT_F(GP(char), p, 0) + 0x34, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    fn_801784C4(p + 0xa5c);
    char* t = p + 0x748;
    PORT_F(F32, p, 0xa00) = 0.0f;
    fn_802D3300(t, 0xff, 0x20, 0x20, 0xff);
    fn_802D2A60(t);
    PORT_F(F32, p, 0x938) = 0.0f;
}
