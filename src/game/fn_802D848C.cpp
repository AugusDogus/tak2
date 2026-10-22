#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D848C(char* p) { F(int, p, 0x1d4) = 1; }
