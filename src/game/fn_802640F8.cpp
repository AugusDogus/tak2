#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802640F8(char* p) { F(int, p, 0x6c) = 0; }
