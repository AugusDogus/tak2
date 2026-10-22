#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80183264(char* p) { F(int, p, 0x10) = 0; }
