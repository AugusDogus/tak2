#include "port/types.h"
extern "C" GP(char) lbl_804056D4;
extern "C" char lbl_8038A828[];
extern "C" char lbl_8038B098[];
extern "C" char* fn_801CD9DC(char*, int, int);
extern "C" void fn_801CDA94(char*);
extern "C" void fn_801CDB30(char*, int, char*);
extern "C" void fn_801CDA84(char*, char*);
typedef GP(char) Ptr;
extern "C" Ptr* fn_80306678(Ptr* out, int name) { char* reg = lbl_804056D4; char* t = lbl_8038A828; char* r = fn_801CD9DC(reg, name, 0xf0); if (!r) { char* o = (char*)operator new(0x114); r = o; fn_801CDA94(r); PORT_F(GP(char), o, 0x18) = lbl_8038B098; fn_801CDB30(r, name, t); fn_801CDA84(reg, r); } *out = r + 0x24; return out; }
// ppcdiff-run: PPC_RET=fn_801CD9DC=0
