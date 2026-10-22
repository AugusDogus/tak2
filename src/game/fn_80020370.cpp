#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* lbl_80404EDC; int fn_802AB650(void*, int); }
extern "C" void fn_80020370(void* a, int pa4) { F(int, F(char*, lbl_80404EDC, 0xdc), 0x7c) = fn_802AB650(a, pa4); }
