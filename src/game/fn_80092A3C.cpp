extern "C" int fn_800929F8(char*);
extern "C" int fn_801F9900(char*, int, int);
extern "C" int fn_80092A00(char*);
extern "C" int fn_80092A3C(char* p, int a, int b) { fn_801F9900(p, a + fn_800929F8(p), b); return fn_80092A00(p); }
