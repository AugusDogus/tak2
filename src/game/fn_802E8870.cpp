#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802E8870(char* p) { F(unsigned short, p, 0x2) |= 1; }
