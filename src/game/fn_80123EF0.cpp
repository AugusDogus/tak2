#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80123EF0(char* p) { F(int, p, 0x1a8) = 1; F(float, p, 0x1ac) = F(float, p, 0x1bc); }
