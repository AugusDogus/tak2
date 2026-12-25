#include "port/types.h"
extern "C" void fn_80118EA8(char*, GP(const char)*, int, char*, int, int, int, int);
extern "C" void fn_80118E08(char* p) { GP(const char) t[3] = { "GEN0760A", "GEN0760B", "GEN0760C" }; fn_80118EA8(p, t, 3, p + 0x6434, 0x14, 3, 0x604, 1); }
