#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 {
    float x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
extern "C" const float lbl_8038AC90[];
static inline V3 Tx(const V3& v, const float* m)
{
    return V3(v.y * m[4] + v.x * m[0] + v.z * m[8] + m[12], v.y * m[5] + v.x * m[1] + v.z * m[9] + m[13], v.y * m[6] + v.x * m[2] + v.z * m[10] + m[14]);
}
static inline char* RecP(char* o) { return F(char* volatile, o, 0x294) + F(volatile int, o, 0x298) * 0x18; }
static inline V3 Dx(const V3& v, const float* m)
{
    return V3(v.y * m[4] + v.x * m[0] + v.z * m[8], v.y * m[5] + v.x * m[1] + v.z * m[9], v.y * m[6] + v.x * m[2] + v.z * m[10]);
}
extern "C" void fn_802FFC48(char* o, V3* a, V3* b, float t)
{
    float* m = (float*)(o + 0x1fc);
    V3 pa = Tx(*a, m);
    V3 pb = Dx(*b, m);
    F(float, RecP(o), 0) = pa.x;
    F(float, RecP(o), 4) = pa.z;
    F(float, RecP(o), 8) = pb.x * F(float, o, 0x164);
    F(float, RecP(o), 0xc) = pb.z * F(float, o, 0x168);
    F(float, RecP(o), 0x10) = lbl_8038AC90[0];
    F(float, RecP(o), 0x14) = t * F(float, o, 0x2a8);
    int n = F(int, o, 0x298) + 1;
    F(int, o, 0x298) = n;
    if (n == F(int, o, 0x29c))
        F(int, o, 0x298) = 0;
    F(int, o, 0x2c8) = 1;
}
