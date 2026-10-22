#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float fn_802AB6B8(void*, void*); void fn_80205B5C(void*, float, float, float); }
extern "C" void fn_801D9D54(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    fn_80205B5C(F(void*, a, 0xc8), z, y, x);
}
