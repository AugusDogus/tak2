#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8018F71C(const char*);   // atoi: the text field at +4 (was int: a truncated pointer on the host; 2026-10-07)
}
extern "C" void fn_802D6964(char* p) { fn_8018F71C(F(char*, p, 0x4)); }
