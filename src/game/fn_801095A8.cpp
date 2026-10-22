#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801095A8(char* p) { F(int, p, 0x174) = 0; }
