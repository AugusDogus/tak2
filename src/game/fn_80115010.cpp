#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80115010(char* p) { F(int, p, 0x5bac) = 1; }
