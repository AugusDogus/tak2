#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80161934(char* p) { F(int, p, 0x1c0) = 1; }
