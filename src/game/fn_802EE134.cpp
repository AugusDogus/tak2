#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802EE134(char* p) { F(int, p, 0x0) = 0; }
