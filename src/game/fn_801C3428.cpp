#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void CmdCon__Output(char*, const char*);   // output
// Log a message when its level is enabled.
extern "C" void fn_801C3428(char* log, int level, const char* msg)
{
    if (level <= F(int, log, 4)) CmdCon__Output(log, msg);
}
