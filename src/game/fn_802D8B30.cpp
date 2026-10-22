#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D8B30(char* p, float a, float b) { F(float, p, 0x1c4) = a; F(float, p, 0x1c8) = b; }
