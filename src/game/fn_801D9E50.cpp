#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float ts_PopFloat(void*, void*); void fn_802062BC(void*, float, float, float); }
extern "C" void Simple__RotateToYAngleRelative(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    fn_802062BC(F(void*, a, 0xc8), z, y, x);
}
