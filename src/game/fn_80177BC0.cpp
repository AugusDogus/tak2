#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80177BC0(char* p) { F(int, p, 0x174) = 0; F(int, p, 0x178) = 0; F(int, p, 0x17c) = 0; }
