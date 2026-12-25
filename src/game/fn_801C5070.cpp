#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C4D08(char*, int, char*, int);   // format integer
// Format the variable's short target into buf (write-only variables refuse).
extern "C" char* VarInt16__GetAsString(char* v, char* buf, int size)
{
    if (F(int, v, 0) & 2) return 0;
    fn_801C4D08(v, *F(unsigned short*, v, 0x48), buf, size);
    return buf;
}
