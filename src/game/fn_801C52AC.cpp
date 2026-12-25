#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int strncpy(char*, const char*, int);   // strncpy
// Copy the string variable's buffer into buf of size bytes, terminated.
extern "C" char* VarString__GetAsString(char* v, char* buf, int size)
{
    int wo = (F(unsigned, v, 0) >> 1) & 1;
    if (wo) return 0;
    strncpy(buf, F(char*, v, 0x40), size - 1);
    buf[size - 1] = wo;
    return buf;
}
