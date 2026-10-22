#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80284458(void*, int);
extern "C" void fn_800D0D1C(char* p) { F(int, p, 0xa1c) = 0; fn_80284458(p, 0); }
