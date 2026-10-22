#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" char lbl_8036077C[];
extern "C" F32 lbl_8036078C[];
extern "C" void fn_8010F194(char*, char*);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" char* fn_8010F250(char*);
extern "C" int fn_80054618(char*, int, int);
extern "C" void fn_8011F058(char* p) { S32 one; fn_8010F194(PORT_F(GP(char), p, 0), p + 8); fn_801150F4(PORT_F(GP(char), p, 0), lbl_8036077C, 1, 0); fn_801187FC(PORT_F(GP(char), p, 0), 0x1d00, 1, 1, 0, 1); one = 1; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0)->F(&one); float v; if (fn_80054618(fn_8010F250(PORT_F(GP(char), p, 0)), 0, 0)) v = PORT_F(F32, p, 0x134); else v = lbl_8036078C[0]; PORT_F(F32, p, 0x1a8) = v; }
