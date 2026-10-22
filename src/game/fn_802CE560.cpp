#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CE560(char* p) { F(int, p, 0xab00) = 0; }
