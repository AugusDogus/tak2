#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800443C8(char* p) { F(int, p, 0x46658) = 0; }
