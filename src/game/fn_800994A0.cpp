#include "port/types.h"
extern "C" char lbl_8036A348[];
extern "C" S32 lbl_80358730[];
extern "C" char lbl_80358740[];
extern "C" char gEvents[];
extern "C" int EventListener__Construct(char*);
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" int sprintf(char*, const char*, ...);
extern "C" int AnimScript__LoadActorThread(char*, char*, int);
extern "C" void AnimScript__RunActorThread(char*);
extern "C" void CEventDispatcher_Register(char*, char*, int);
extern "C" char* fn_800994A0(char* p, int n) { char* t = p + 0x1c; EventListener__Construct(p); PORT_F(GP(char), p, 0x18) = lbl_8036A348; Memset(t, 0, 0x1cc); __builtin_memcpy((S32*)(p + 0xec), lbl_80358730, 13); char buf[256]; sprintf(buf, lbl_80358740, n); if (AnimScript__LoadActorThread(t, buf, 0)) { AnimScript__RunActorThread(t); CEventDispatcher_Register(gEvents, p, 0x80000); } return p; }
