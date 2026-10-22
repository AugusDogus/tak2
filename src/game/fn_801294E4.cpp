#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801294E4(char* p) { F(int, p, 0x150) = 0; }
