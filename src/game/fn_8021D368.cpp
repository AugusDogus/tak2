#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8021D368(char* p) { F(int, p, 0x10fc) = 0; F(int, p, 0x1100) = 0; }
