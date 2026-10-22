#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C132C(char* p) { F(int, p, 0x804) = 0; }
