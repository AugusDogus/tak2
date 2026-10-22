#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CED50(char* p, float f) { F(float, p, 0xaadc) = f; }
