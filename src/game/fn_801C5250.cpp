#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int strncpy(char*, const char*, int);   // strncpy
// Copy s into the string variable's buffer (+0x40, size +0x44), terminated.
extern "C" int VarString__SetFromString(char* v, const char* s)
{
    int ro = F(int, v, 0) & 1;
    if (ro) return 0;
    strncpy(F(char*, v, 0x40), s, F(int, v, 0x44));
    F(char*, v, 0x40)[F(int, v, 0x44) - 1] = ro;
    return 1;
}
