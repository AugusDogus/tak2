#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Whether the model is hidden.
extern "C" int fn_80084CB0(char* o)
{
    return F(unsigned short, F(char*, o, 0x30), 2) & 1;
}
