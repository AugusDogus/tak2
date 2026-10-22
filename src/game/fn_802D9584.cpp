#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D9584(char* p, float v) { F(float, p, 0x1d8) = v; }
