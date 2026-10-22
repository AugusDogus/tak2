#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, void*); char* fn_801D5FBC(void*, void*, int); }
extern "C" void fn_801DE884(void* a, void* b) {
    int v = fn_802AB650(a, b) != 0;
    F(int, fn_801D5FBC(a, b, 0), 0x610) = v;
}
