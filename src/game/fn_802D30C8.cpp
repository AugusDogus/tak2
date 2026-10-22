#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D30C8(char* p, float a, float b) { F(float, p, 0x34) = a; F(float, p, 0x38) = b; }
