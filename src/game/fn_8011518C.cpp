#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float ScriptGetVariableFloat(void*, int, int);
extern "C" float fn_8011518C(char* a, int b, int c) { return ScriptGetVariableFloat(F(void*, a, 0x80), c, b); }
