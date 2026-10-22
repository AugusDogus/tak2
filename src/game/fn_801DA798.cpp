#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, int); void fn_8020B5C8(void*, int); }
extern "C" void fn_801DA798(char* a, int pa4) { int b = fn_802AB650(a, pa4) != 0; fn_8020B5C8(F(void*, a, 0xc8), b); }
