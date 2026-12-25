#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(F32*); };
extern "C" char lbl_80364770[];
extern "C" F32 lbl_80364780[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8010F2C8(char*, float, float, float, char*);
extern "C" void fn_80157384(char* p) { F32 v; CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80364770, 1, 0); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3c4)->F(&v); char* q = PORT_F(GP(char), p, 0); fn_8010F2C8(q, PORT_F(F32, p, 0x138), v, lbl_80364780[0], q + 0x34); }
