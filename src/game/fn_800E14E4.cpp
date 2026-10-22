#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035D728[];
extern "C" F32 lbl_8035D72C[];
extern "C" char lbl_8035D724[];
extern "C" int fn_801C0C2C(char*, char*, int, float, float);
extern "C" char* fn_80190DEC(char*, const char*);
extern "C" void fn_80190CB4(char*, const char*);
extern "C" int fn_801C9E8C(char*, char*, int, float);
extern "C" int fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_800E14E4(char* p, char* name) { if (!name) return; float k = lbl_8035D728[0]; char* pos = p + 0x34; fn_801C0C2C(name, pos, 0, k, lbl_8035D72C[0]); char buf[100]; fn_80190DEC(buf, name); fn_80190CB4(buf, lbl_8035D724); fn_801C9E8C(p + 0x9ac, buf, 0, k); fn_8028D774(name, pos, 0, 0, 0, 0, lbl_8035D72C[0], k, k, k, 0, -1, 0, 0); }
