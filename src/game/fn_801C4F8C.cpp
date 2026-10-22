#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C4D08(char*, int, char*, int);   // format integer
// Format the variable's unsigned integer target into buf (write-only variables refuse).
extern "C" char* fn_801C4F8C(char* v, char* buf, int size)
{
    if (F(int, v, 0) & 2) return 0;
    fn_801C4D08(v, *F(int*, v, 0x48), buf, size);
    return buf;
}
