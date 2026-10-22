#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_801D5FBC(void*, void*, int); int fn_802AB650(void*, void*); }
extern "C" void fn_801DA6B4(void* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(int, o, 0x3f0) = fn_802AB650(a, b);
}
