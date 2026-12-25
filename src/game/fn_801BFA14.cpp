#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void memcpy(void*, const void*, ...);    // called without a prototype in the original (crclr)
int FileHandle__Write(void*, void*, int, int); // write
}
// Stream write (file streams only): grow the size, then copy through the 64 KB buffer.
extern "C" int File_Write(char* s, const char* d, int n)
{
    if (F(void*, s, 0)) return 0;
    int p = F(int, s, 0x10) + n;
    F(int, s, 0x10) = p;
    if (p > F(int, s, 0xc)) F(int, s, 0xc) = p;
    const char* data = d;
    while (n) {
        if (F(int, s, 0x1c) == 0x10000) {
            if (!FileHandle__Write(F(void*, s, 0x14), F(void*, s, 0x18), 0x10000, 0)) return 0;
            F(int, s, 0x1c) = 0;
        }
        int k = n;
        int room = 0x10000 - F(int, s, 0x1c);
        if (room < n) k = room;
        if (k > 0) {
            n -= k;
            memcpy(F(char*, s, 0x18) + F(int, s, 0x1c), data, k);
            data += k;
            F(int, s, 0x1c) += k;
        }
    }
    return 1;
}
