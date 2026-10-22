#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D32EC(char* p, float a, float b, float c, float d) { F(float, p, 0x50) = d; F(float, p, 0x54) = a; F(float, p, 0x58) = b; F(float, p, 0x5c) = c; }
