#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D9578(char* p, float a, float b) { F(float, p, 0x1d0) = a; F(float, p, 0x1d4) = b; }
