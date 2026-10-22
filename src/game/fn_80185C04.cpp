#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80185C04(char* p, char* q) { F(int, p, 0x0) = 1; F(float, p, 0x14) = F(float, q, 0x0); }
