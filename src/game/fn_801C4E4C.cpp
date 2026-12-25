#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int VarInt__Parse(char*, const char*);   // parse integer
// Parse an integer into the variable's target (read-only variables refuse).
extern "C" int fn_801C4E4C(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    *F(int*, v, 0x48) = VarInt__Parse(v, s);
    return 1;
}
