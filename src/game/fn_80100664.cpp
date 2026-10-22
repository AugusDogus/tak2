#include "port/types.h"
struct T { S32 v[0x15]; };
extern "C" T lbl_8035F108[];
extern "C" int fn_80100664(int i) { T t = lbl_8035F108[0]; return t.v[i]; }
