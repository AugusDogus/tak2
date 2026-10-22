#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802A2744(char* p) { F(int, p, 0x8) |= 0x8; }
