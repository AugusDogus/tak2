#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" V3 lbl_8035FED0[];
extern "C" void fn_80118EA8(char*, V3*, int, char*, int, int, int, int);
extern "C" void fn_80118E08(char* p) { V3 t = lbl_8035FED0[0]; fn_80118EA8(p, &t, 3, p + 0x6434, 0x14, 3, 0x604, 1); }
