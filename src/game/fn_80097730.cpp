#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* ts_PopInt(void*, void*); float ts_PopFloat(void*, void*); }
extern "C" void Light__SetIntensity(void* a, void* b) {
    char* o = ts_PopInt(a, b);
    F(float, o, 0x60) = ts_PopFloat(a, b);
}
