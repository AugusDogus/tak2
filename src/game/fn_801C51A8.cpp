#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C4D08(char*, int, char*, int);   // format integer
// Format the variable's byte target into buf (write-only variables refuse).
extern "C" char* VarInt8__GetAsString(char* v, char* buf, int size)
{
    if (F(int, v, 0) & 2) return 0;
    fn_801C4D08(v, *F(unsigned char*, v, 0x48), buf, size);
    return buf;
}
