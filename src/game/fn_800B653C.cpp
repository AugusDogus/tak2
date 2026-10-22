#include "port/types.h"
extern "C" char* fn_800B6220(int);
extern "C" int fn_800D8010(char*, int);
extern "C" int fn_800DA568(char*, int, int);
extern "C" int fn_800B653C(int id) { char* o = fn_800B6220(id); if (!o) return 0; int n = PORT_F(S32, o, 8); int c = fn_800D8010(o, 2); if (c > 0) c -= fn_800DA568(o, 5, 2); if (!c) { n -= fn_800DA568(o, 5, -1); if (n < 0) n = 0; } return n; }
