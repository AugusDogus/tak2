#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void memcpy(void*, const void*, ...);   // called without a prototype in the original (crclr)
// Stream read-line from in-memory data (up to size-1 bytes, including the '\n'), terminated.
extern "C" int fn_801BFC48(char* s, char* buf, int size)
{
    if (!buf || !F(char*, s, 0)) return 0;
    int left = F(int, s, 0xc) - F(int, s, 0x10);
    if (!left) return 0;
    char* src = F(char*, s, 0) + F(int, s, 0x10);
    size--;
    char* q = src;
    int i = 0;
    char* d = buf;
    while (i < size && i < left) {
        i++;
        *d++ = *q++;
        if (d[-1] == '\n') break;
    }
    memcpy(buf, src, i);
    buf[i] = 0;
    F(int, s, 0x10) += i;
    return 1;
}
