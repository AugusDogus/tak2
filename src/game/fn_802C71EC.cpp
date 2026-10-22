#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C71EC(char* p, int v) { F(char, p, 0x10) &= ~0x20; if (v) F(char, p, 0x10) |= 0x20; }
