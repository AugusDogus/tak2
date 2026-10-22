#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80106B88(char* p) { F(int, p, 0x7c) = 1; }
