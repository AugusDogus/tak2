#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float ts_PopFloat(void*, void*); void fn_802057D4(void*, float, float, float); }
extern "C" void Simple__RotateToXAngle(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    fn_802057D4(F(void*, a, 0xc8), z, y, x);
}
