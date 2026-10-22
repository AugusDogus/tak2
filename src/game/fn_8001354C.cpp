#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, int); void fn_800939F8(void*, int); }
extern "C" void fn_8001354C(char* a, int pa4) { int b = fn_802AB650(a, pa4) != 0; fn_800939F8(F(void*, a, 0xc8), b); }
