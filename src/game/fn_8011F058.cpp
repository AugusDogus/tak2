#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void F(S32*); };
extern "C" void fn_8010F194(char*, char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" char* fn_8010F250(char*);
extern "C" int fn_80054618(char*, int, int);
extern "C" void fn_8011F058(char* p) { fn_8010F194(PORT_F(GP(char), p, 0), p + 8); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), "underControl", 1, 0); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x1d00, 1, 1, 0, 1); V* o = PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3e0); S32 one = 1; o->F(&one); float v; if (fn_80054618(fn_8010F250(PORT_F(GP(char), p, 0)), 0, 0)) v = PORT_F(F32, p, 0x134); else v = 0.0f; PORT_F(F32, p, 0x1a8) = v; }
