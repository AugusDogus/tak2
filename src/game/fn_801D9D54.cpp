#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float ts_PopFloat(void*, void*); void fn_80205B5C(void*, float, float, float); }
extern "C" void Simple__RotateToYAngle(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    fn_80205B5C(F(void*, a, 0xc8), z, y, x);
}
