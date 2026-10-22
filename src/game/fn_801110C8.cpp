#include "port/types.h"
struct L { char pad[0x20]; U32 f; char pad2[0x10]; };
extern "C" L lbl_80399440[];
extern "C" GP(char) lbl_80404EDC;
extern "C" GP(char) lbl_80404F64;
extern "C" F32 lbl_8035F9CC[];
extern "C" void fn_8003C2D8(char*);
extern "C" void fn_8010F7AC(char*, int);
extern "C" void fn_80115A54(char*, float);
extern "C" void fn_80110C5C(char*, int);
extern "C" void fn_80071874(char*);
extern "C" void fn_801110C8(char* p) { fn_8003C2D8(PORT_F(GP(char), lbl_80404EDC, 0x54a0)); fn_8010F7AC(p, 0); fn_80115A54(p, lbl_8035F9CC[0]); fn_80110C5C(p, 1); if (!(lbl_80399440[PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4)].f & 0x80)) fn_80071874(PORT_F(GP(char), lbl_80404EDC, 0x54a4)); }
