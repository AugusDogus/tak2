#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_801D5FBC(void* a, void* b, int c); void fn_802AB564(void* a, void* b, int c); }
extern "C" void fn_800196C8(void* a, void* b) { char* o = fn_801D5FBC(a, b, 0); fn_802AB564(a, b, F(int, o, 0x60fc)); }
