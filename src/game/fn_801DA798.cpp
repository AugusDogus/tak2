#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); void fn_8020B5C8(void*, int); }
extern "C" void Simple__HideShadow(char* a, int pa4) { int b = ts_PopInt(a, pa4) != 0; fn_8020B5C8(F(void*, a, 0xc8), b); }
