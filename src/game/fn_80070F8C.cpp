#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80070F8C(char* p) { F(int, p, 0x54) = 1; }
