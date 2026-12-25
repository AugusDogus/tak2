#include "port/types.h"
extern "C" S32 lbl_804050D8;
extern "C" GP(char) lbl_80406430;
extern "C" GP(char) lbl_80406434;
extern "C" GP(char) lbl_80406438;
extern "C" GP(char) lbl_8040643C;
extern "C" GP(char) lbl_804050DC;
extern "C" GP(char) lbl_804050E0;
extern "C" GP(char) gSurfaces;
extern "C" char lbl_80353B44[];
extern "C" char lbl_80353B58[];
extern "C" char* fn_801CE078(void*); extern "C" char* fn_800EDB58(void*); extern "C" char* fn_800E941C(void*); extern "C" char* fn_800E9DAC(void*);
extern "C" void fn_801CE17C(char*, char*); extern "C" void fn_801CEB18(char*, char*); extern "C" int fn_800EDBE8(char*, char*, char*); extern "C" void TableSet__NotifyBeginLoad(char*); extern "C" int fn_801CE6D4(char*, char*); extern "C" void fn_800E99CC(char*); extern "C" void fn_800EA024(char*);
extern "C" char* fn_800E84FC(char* p) { if (!lbl_804050D8) { lbl_80406430 = fn_801CE078(operator new(0xc)); lbl_80406434 = fn_800EDB58(operator new(0x24)); lbl_804050DC = lbl_80406438 = fn_800E941C(operator new(0x30)); lbl_804050E0 = lbl_8040643C = fn_800E9DAC(operator new(0x30)); fn_801CE17C(lbl_80406430, lbl_80353B44); fn_801CEB18(lbl_80406434, lbl_80406438); fn_801CEB18(lbl_80406434, lbl_8040643C); fn_800EDBE8(lbl_80406434, lbl_80406430, gSurfaces); TableSet__NotifyBeginLoad(lbl_80406434); fn_801CE6D4(lbl_80406434, lbl_80353B58); fn_800E99CC(lbl_80406438); fn_800EA024(lbl_8040643C); } lbl_804050D8++; return p; }
