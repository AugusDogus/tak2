#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D953C(char* p, float v) { F(float, p, 0x1b8) = v; }
