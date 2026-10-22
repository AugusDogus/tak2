#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D9788(char* p) { F(int, p, 0x4) = 0; }
