#include "port/types.h"
struct Out { char pad[0x27e4]; S32 yMode; F32 yB, yA, yT; S32 xMode; F32 xV, xS;
    void StopY(int m, float t) { yMode = m; yT = t; }
    void StopX() { xMode = 0; xV = 0.0f; }
    void SetY(int m, float t, float b, float a) { yMode = m; yB = b; yT = t; yA = a; }
    void SetX(int m, float v, float s) { xMode = m; xV = v; xS = s; } };
struct C { char pad[0xf0]; GP(Out) o; char padf4[0x78]; F32 yaw; };
extern "C" int fn_8010A0A8(C*, F32*, F32*);
extern "C" void fn_80131DD0(Out*);
extern "C" void fn_801097B4(C* p) { F32 a, b; if (fn_8010A0A8(p, &a, &b)) { p->o->SetY(1, 0.0f, 1.0f, p->yaw); p->o->SetX(1, b, a); } else { p->o->StopY(3, 0.0f); p->o->StopX(); } fn_80131DD0(p->o); }
// ppcdiff-run: PPC_RET=fn_8010A0A8=1
// ppcdiff-run: PPC_RET=fn_8010A0A8=0
