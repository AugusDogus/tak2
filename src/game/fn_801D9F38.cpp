#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { float ts_PopFloat(void*, void*); void fn_80205F14(void*, float, float, float); }
extern "C" void Simple__RotateToZAngle(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    fn_80205F14(F(void*, a, 0xc8), z, y, x);
}
