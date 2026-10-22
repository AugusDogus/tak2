#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3198(char* p, float v) { F(float, p, 0x2c) = v; }
