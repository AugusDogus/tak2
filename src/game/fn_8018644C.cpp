#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8018644C(char* p, char* q) { F(int, p, 0x0) = 1; F(int, p, 0x14) = F(int, q, 0x0); }
