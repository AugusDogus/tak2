#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" void fn_80140B64(char*, char*);
extern "C" void fn_80140BC0(char*, char*);
extern "C" void fn_8010F194(char*, char*);
extern "C" void fn_8013E698(char* p) { char* q = PORT_F(GP(char), p, 0xf0); fn_80140B64(q + 0x128, q + 0x130); q = PORT_F(GP(char), p, 0xf0); fn_80140BC0(q + 0x128, q + 0x568); fn_8010F194(PORT_F(GP(char), p, 0), p + 8); PORT_F(S32, p, 0x130) = -1; V* v = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0); S32 one = 1; v->F(&one); }
