#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802C8710(char* p, int a, int b) { F(int, p, 0x810) = a; F(int, p, 0x80c) = b; }
