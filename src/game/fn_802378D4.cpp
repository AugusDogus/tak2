#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802378D4(char* p, int a, int b) { F(int, p, 0x0) = a; F(int, p, 0x4) = b; }
