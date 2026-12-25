#include "port/types.h"
extern "C" GP(char) gConsole;
extern "C" const char lbl_80358710[];
extern "C" const char lbl_80358720[];
extern "C" char* ts_PopInt(char*, int);
extern "C" void CmdCon__PrintNotify(char*, const char*, ...);
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
extern "C" void List__PrintConsole(char* p, int i) { char* t = ts_PopInt(p, i); CmdCon__PrintNotify(gConsole, lbl_80358710, PORT_F(S32, t, 4)); for (int k = 0; k < PORT_F(S32, t, 4); k++) CmdCon__PrintNotify(gConsole, lbl_80358720, k, (*PORT_F(GP(A), t, 0))[k]); }
