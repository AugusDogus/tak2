#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); void fn_800939F8(void*, int); }
extern "C" void Fighter__EnableWeapon(char* a, int pa4) { int b = ts_PopInt(a, pa4) != 0; fn_800939F8(F(void*, a, 0xc8), b); }
