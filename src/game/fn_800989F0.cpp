#include "port/types.h"
extern "C" char lbl_8034BB90[];
extern "C" char gDataPath[];
extern "C" int ts_PopInt(char*, int);
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int strcasecmp(char*, char*);
extern "C" int fn_801CBBE8(char*, int, char*, int, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void List__FillWithIntancesFromBaseName(char* p, int i) { int k = ts_PopInt(p, i); int r = 0; S32 own; char* h = ts_PopString(p, i, &own); if (h && strcasecmp(h, lbl_8034BB90)) r = fn_801CBBE8(gDataPath, k, h, 0, 0); if (own && h) delete[] h; ts_PushInt(p, i, r); }
