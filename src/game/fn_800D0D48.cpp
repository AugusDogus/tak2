#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80284458(void*, int);
extern "C" void fn_800D0D48(char* p) { F(int, p, 0xa1c) = 0x1; fn_80284458(p, 0x1); }
