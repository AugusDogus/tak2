#include "port/types.h"
extern "C" char* ts_PopInt(char*, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void List__Count(char* p, int b) { ts_PushInt(p, b, PORT_F(S32, ts_PopInt(p, b), 4)); }
