#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D31EC(char* p, float v) { F(float, p, 0x4c) = v; }
