#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3494(char* p, float a, float b, float c, float d) { F(float, p, 0x60) = d; F(float, p, 0x64) = a; F(float, p, 0x68) = b; F(float, p, 0x6c) = c; }
