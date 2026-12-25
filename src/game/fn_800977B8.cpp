#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { char* ts_PopInt(void*, void*); float ts_PopFloat(void*, void*); }
extern "C" void Light__SetQuadraticAttenuation(void* a, void* b) {
    char* o = ts_PopInt(a, b);
    F(float, o, 0x58) = ts_PopFloat(a, b);
}
