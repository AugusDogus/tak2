#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void CMenuItem_SetSize(char* p, float a, float b) { F(float, p, 0x3c) = a; F(float, p, 0x40) = b; }
