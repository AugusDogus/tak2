#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Reset a resource handle (in-place init; returns p).
extern "C" char* fn_801BF4E4(char* p)
{
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 1;
    F(int, p, 0x10) = 0;
    F(int, p, 0x14) = 0;
    F(int, p, 0x8) = 0;
    F(int, p, 0x18) = 0;
    F(int, p, 0x1c) = 0;
    return p;
}
