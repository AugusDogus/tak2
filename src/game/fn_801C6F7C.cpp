#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Reader init: source, data pointer (+0x1c into it), position 0.
extern "C" void fn_801C6F7C(char* r, char* src)
{
    F(char*, r, 0) = src;
    F(char*, r, 4) = src + 0x1c;
    F(int, r, 0x34) = 0;
}
