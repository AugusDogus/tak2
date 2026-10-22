#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80145D90(char* p) { F(int, p, 0x168) = 1; }
