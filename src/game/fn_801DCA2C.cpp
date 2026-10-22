#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, int); void fn_801E3D78(void*, int); }
extern "C" void fn_801DCA2C(char* a, int pa4) { int b = fn_802AB650(a, pa4) != 0; fn_801E3D78(F(void*, a, 0xc8), b); }
