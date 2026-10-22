#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D30A8(char* p, float a, float b) { F(float, p, 0x44) = a; F(float, p, 0x48) = b; }
