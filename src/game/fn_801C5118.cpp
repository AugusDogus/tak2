#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801C4B6C(char*, const char*);   // parse integer
// Parse a 8-bit integer into the variable target: unsigned keeps the low byte; signed keeps 7 bits,
// and a negative value stores the HIGH byte of -(-i & 0x7f) (0xff), as the original does.
extern "C" int fn_801C5118(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    int i = fn_801C4B6C(v, s);
    if (F(int, v, 0x40))
        *F(unsigned char*, v, 0x48) = *(unsigned char*)((char*)&i + 3);
    else if (i < 0)
        *F(unsigned char*, v, 0x48) = (unsigned)-(-i & 0x7f) >> 24;
    else
        *F(unsigned char*, v, 0x48) = *(unsigned char*)((char*)&i + 3) & 0x7f;
    return 1;
}
