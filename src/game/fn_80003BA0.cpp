#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80003BA0(char* p) { F(int, p, 0x8) = 12; }
