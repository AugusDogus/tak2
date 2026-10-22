#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void memcpy(void*, const void*, int);
// Stream read from in-memory data: up to n bytes; returns the count.
extern "C" int fn_801BFBC8(char* s, void* buf, int n)
{
    if (!buf || !F(char*, s, 0)) return 0;
    int left = F(int, s, 0xc) - F(int, s, 0x10);
    if (!left) return 0;
    if (n > left) n = left;
    memcpy(buf, F(char*, s, 0) + F(int, s, 0x10), n);
    F(int, s, 0x10) += n;
    return n;
}
