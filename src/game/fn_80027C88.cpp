#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_801D5FBC(void*, void*, int); int fn_802AB650(void*, void*); }
extern "C" void fn_80027C88(void* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(int, o, 0x88c) = fn_802AB650(a, b);
}
