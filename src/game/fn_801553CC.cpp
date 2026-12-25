#include "port/types.h"
extern "C" F32 lbl_80406F88;
extern "C" U32 lbl_803C5DFC[];
extern "C" int fn_801169A4(char*, U32*, int, char*, int, float, float, float);
extern "C" int fn_80087078(char*);
extern "C" int fn_801550A4(char*);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" GP(char) lbl_80404EDC;
struct Vars { S32 v[32]; void Set(int i, int x) { v[i] = x; } };
struct S { S32 a; GP(Vars) vars; GP(char) o; S32 active; };
extern "C" void fn_801553CC(S* p) {
    float t = 0.0f;
    int s = 0;
    p->active = 0;
    if (fn_801169A4(p->o, lbl_803C5DFC, 4, p->o + 0x64dc, 0, 5.0f, lbl_80406F88 * 360.0f, 5.0f) && fn_80087078(PORT_F(GP(char), p->o, 0x64dc)) && PORT_F(S32, PORT_F(GP(char), p->o, 0x64dc), 0x4f0) != PORT_F(S32, PORT_F(GP(char), p->o, 0x5bf8), 0x1b8) && fn_801550A4(p->o)) {
        p->active = 1;
        s = 0x11;
    } else p->vars->Set(15, 0);
    p->vars->Set(15, 0);
    fn_8005559C(lbl_80404EDC + 0x516c, s, 0, t);
}
