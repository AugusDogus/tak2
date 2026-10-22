#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8018277C(char* p) { F(int, p, 0x134) |= 0x80000000; }
