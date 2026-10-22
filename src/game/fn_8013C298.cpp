#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8013C298(char* p) { F(int, p, 0x2a64) = 1; }
