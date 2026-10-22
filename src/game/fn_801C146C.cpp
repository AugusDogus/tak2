#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Game clock reset: 17 ms frames (mode 3).
extern "C" void fn_801C146C(char* c)
{
    unsigned ms = 17;
    float f = (float)ms * 0.001f;
    F(int, c, 0x3c) = 3;
    F(int, c, 0x18) = 0;
    F(float, c, 0x28) = f;
    F(float, c, 0x30) = 0.0f;
    F(int, c, 0) = 0;
    F(int, c, 8) = 0;
    F(unsigned, c, 0x10) = ms;
    F(int, c, 0x14) = 0;
    F(float, c, 0x1c) = f;
    F(float, c, 0x20) = 0.0f;
    F(float, c, 0x24) = 0.0f;
    F(float, c, 0x2c) = 0.0f;
}
