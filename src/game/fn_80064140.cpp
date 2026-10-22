#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Constructor of the parameter block: sizes 128 x 32, texture span 0.0859375..0.9140625, scale 1,
// the rest 0 (owns its literals).
extern "C" char* fn_80064140(char* o)
{
    float zero = 0.0f;
    float w = 128.0f;
    float h = 32.0f;
    float one = 1.0f;
    float u0 = 0.0859375f;
    float u1 = 0.9140625f;
    F(float, o, 0x1c) = one;
    F(float, o, 0xc) = w;
    F(float, o, 0x10) = h;
    F(float, o, 0x20) = one;
    F(float, o, 0x14) = u0;
    F(float, o, 0x4) = zero;
    F(float, o, 0x18) = u1;
    F(float, o, 0x8) = zero;
    F(int, o, 0x24) = 0;
    F(float, o, 0x28) = zero;
    F(int, o, 0x30) = 0;
    F(float, o, 0x2c) = zero;
    F(int, o, 0x34) = 0;
    F(int, o, 0x38) = 0;
    return o;
}
