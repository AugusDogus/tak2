#include "port/types.h"
extern "C" int fn_80099664(char*);
extern "C" S32 fn_802A5FA4(char*, char*);
extern "C" int fn_802A6598(char*, int);
extern "C" int fn_801D5F04(char*, int, int, int);
extern "C" void fn_802A6400(char*, char*, S32);
extern "C" int fn_802A65C0(char*, int);
extern "C" void fn_8009966C(char*);
extern "C" void fn_800996AC(char* p, char* d, int save) { if (save) { char* t = p + 0x1c; *(S32*)d = fn_802A5FA4(t, d + fn_80099664(p)); } else { char* t = p + 0x1c; int r = -2; int h = fn_802A6598(t, 3); if (h != -1) r = fn_801D5F04(t, h, 0, 0); if (r == -2) fn_802A6400(t, d + fn_80099664(p), *(S32*)d); h = fn_802A65C0(t, 3); if (h != -1) fn_801D5F04(t, h, 0, 1); } fn_8009966C(p); }
