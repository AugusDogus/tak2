#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8003DB28(char* p, int v) { F(int, p, 0x19c) = v; }
