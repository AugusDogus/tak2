#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CEC3C(char* p, float a, float b, float c, float d) {
    F(float, p, 0xaa8c) = a;
    F(float, p, 0xaa90) = b;
    F(float, p, 0xaa94) = c;
    F(float, p, 0xaa98) = d;
}
