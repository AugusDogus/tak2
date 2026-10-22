#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80275DD0(char* p) { F(unsigned short, p, 0x2) &= ~1; }
