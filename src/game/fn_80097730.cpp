#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* fn_802AB650(void*, void*); float fn_802AB6B8(void*, void*); }
extern "C" void fn_80097730(void* a, void* b) {
    char* o = fn_802AB650(a, b);
    F(float, o, 0x60) = fn_802AB6B8(a, b);
}
