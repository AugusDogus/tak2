#include "port/types.h"
extern "C" int fn_801C0C2C(char*, char*, int, float, float);
extern "C" char* fn_80190DEC(char*, const char*);
extern "C" void fn_80190CB4(char*, const char*);
extern "C" int fn_801C9E8C(char*, char*, int, float);
extern "C" int fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_800E14E4(char* p, char* name) { if (!name) return; float k = 1.0f; char* pos = p + 0x34; fn_801C0C2C(name, pos, 0, k, 0.0f); char buf[100]; fn_80190DEC(buf, name); fn_80190CB4(buf, "2"); fn_801C9E8C(p + 0x9ac, buf, 0, k); fn_8028D774(name, pos, 0, 0, 0, 0, 0.0f, k, k, k, 0, -1, 0, 0); }
