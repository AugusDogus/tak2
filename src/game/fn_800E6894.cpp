#include "port/types.h"
extern "C" char* fn_800863A8(char*, int);
extern "C" void fn_80084C54(char*);
extern "C" void fn_800E6894(char* p) { char* q = fn_800863A8(p + 0x2908, 0); if (q) fn_80084C54(q); }
