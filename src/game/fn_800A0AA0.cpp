#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void F(); VS2(d) virtual void G(); };
extern "C" F32 lbl_8035A420[];
extern "C" const F32 lbl_8035A424[];
extern "C" int fn_802503A4(V*, int);
extern "C" int fn_8028AC10(void);
extern "C" void fn_8023C384(V*, int);
extern "C" void fn_800A0B50(V*);
extern "C" void fn_801B05A4(V*);
extern "C" int fn_800A0AA0(V* p, int a) { int r = fn_802503A4(p, a); PORT_F(F32, p, 0x7c) = lbl_8035A420[0]; PORT_F(S32, p, 0xd8) = fn_8028AC10(); fn_8023C384(p, 1); fn_800A0B50(p); fn_801B05A4(p); p->F(); p->G(); PORT_F(S32, p, 0x88) = 1; PORT_F(F32, p, 0x358) = lbl_8035A424[0]; PORT_F(S32, p, 0x35c) = 0; return r; }
