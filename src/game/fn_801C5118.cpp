#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int VarInt__Parse(char*, const char*);   // parse integer
// Parse a 8-bit integer into the variable target: unsigned keeps the low byte; signed keeps 7 bits,
// and a negative value stores the HIGH byte of -(-i & 0x7f) (0xff), as the original does.
extern "C" int VarInt8__SetFromString(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    int i = VarInt__Parse(v, s);
    if (F(int, v, 0x40))
        *F(unsigned char*, v, 0x48) = *(unsigned char*)((char*)&i + 3);
    else if (i < 0)
        *F(unsigned char*, v, 0x48) = (unsigned)-(-i & 0x7f) >> 24;
    else
        *F(unsigned char*, v, 0x48) = *(unsigned char*)((char*)&i + 3) & 0x7f;
    return 1;
}
