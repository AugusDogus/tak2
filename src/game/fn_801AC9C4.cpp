#include "port/types.h"
extern "C" int OSSendMessage(char*, int, int);
extern "C" void fn_801AC9C4(char* p, int a) { OSSendMessage(p + 0x35c, a, 1); }
