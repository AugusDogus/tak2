#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); void fn_80093B04(void*, int); }
extern "C" void Fighter__SetWeaponHand(char* a, int pa4) { int b = ts_PopInt(a, pa4) != 0; fn_80093B04(F(void*, a, 0xc8), b); }
