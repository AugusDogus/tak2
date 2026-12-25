#include "port/types.h"
extern "C" const char lbl_8034BB90[];
extern "C" char* ts_PopInt(char*, int);
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int strcasecmp(char*, const char*);
extern "C" int fn_801D5B38(char*, char*);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void List__FillWithEnvActorsFromBaseName(char* p, int i) { char* o = ts_PopInt(p, i); int r = 0; S32 own; char* h = ts_PopString(p, i, &own); if (h && strcasecmp(h, lbl_8034BB90)) r = fn_801D5B38(o, h); if (own && h) delete[] h; ts_PushInt(p, i, r); }
