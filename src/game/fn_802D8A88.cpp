#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D8A88(char* p, float v) { F(float, p, 0x1ac) = v; }
