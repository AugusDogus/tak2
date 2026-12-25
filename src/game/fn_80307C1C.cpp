#include "port/types.h"
extern "C" char lbl_8038B4E0[];
extern "C" char lbl_80384500[];
extern "C" void SceneMgr__DetachInstance(char*, int);
extern "C" int MemFree(char*);
extern "C" void RenderNode__Destroy(char* p, int f) { PORT_F(GP(char), p, 0) = lbl_8038B4E0; SceneMgr__DetachInstance(PORT_F(GP(char), p, 0x40), 0); MemFree(PORT_F(GP(char), p, 0x40)); MemFree(PORT_F(GP(char), p, 0x44)); PORT_F(GP(char), p, 0) = lbl_80384500; if (f & 1) operator delete(p); }
