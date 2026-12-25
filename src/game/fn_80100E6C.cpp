#include "port/types.h"
extern "C" char lbl_8036EA28[];
extern "C" char lbl_8036E9E8[];
extern "C" char* fn_80210EEC(char*);
extern "C" char* fn_801CA3F4(char*);
extern "C" void fn_802118D4(char*, float);
struct C { char p0[0xc]; GP(char) vt; char p10[0x11c]; char msg[0x18]; GP(char) vt2; S32 m148, m14c, m150, m154, m158, m15c; F32 m160, m164, m168; char p16c[0x10]; F32 m17c, m180, m184; char p188[0xc]; S32 m194; };
extern "C" C* fn_80100E6C(C* p) { fn_80210EEC((char*)p); fn_801CA3F4(p->msg); p->vt2 = lbl_8036EA28; p->vt = lbl_8036E9E8; p->m148 = 0; p->m14c = 0; p->m150 = 0; p->m158 = 0; p->m15c = 0; p->m160 = 0.0f; p->m164 = 0.0f; p->m168 = 5.0f; p->m17c = 0.0f; p->m184 = 0.0f; p->m194 = 1; fn_802118D4((char*)p, 0.5f); return p; }
