#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801B90DC(void*, void*, int, int);   // write
// Stream flush: write the buffered bytes.
extern "C" void fn_801BF8F8(char* s)
{
    if (F(void*, s, 0x18)) {
        if (F(int, s, 0x1c)) fn_801B90DC(F(void*, s, 0x14), F(void*, s, 0x18), F(int, s, 0x1c), 0);
        F(int, s, 0x1c) = 0;
    }
}
