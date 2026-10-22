#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802CE570(char* p) { return F(int, p, 0xab00); }
