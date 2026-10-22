#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_802AB650(void*, void*); float fn_802AB6B8(void*, void*); }
extern "C" void fn_800977B8(void* a, void* b) {
    char* o = fn_802AB650(a, b);
    F(float, o, 0x58) = fn_802AB6B8(a, b);
}
