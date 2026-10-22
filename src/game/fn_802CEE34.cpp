#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CEE34(char* p, float a, float b, float c, float d) {
    F(float, p, 0xaae8) = a;
    F(float, p, 0xaaec) = b;
    F(float, p, 0xaaf0) = c;
    F(float, p, 0xaaf4) = d;
}
