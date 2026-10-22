#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float fn_802AB6B8(void*, void*); void fn_802057D4(void*, float, float, float); }
extern "C" void fn_801D9BE0(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    fn_802057D4(F(void*, a, 0xc8), z, y, x);
}
