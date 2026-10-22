#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80093B2C(char* p) { F(int, p, 0x77c) = 13; }
