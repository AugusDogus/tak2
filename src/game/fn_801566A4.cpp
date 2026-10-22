#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801566A4(char* p) { F(int, p, 0x12c) = 0; }
