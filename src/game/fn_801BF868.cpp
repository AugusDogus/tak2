#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BF8F8(char*);
void fn_801BAC74(void*);                 // free
void fn_801B91B0(void*, int);            // close file
}
// Stream close: flush, free the write buffer, close the file, free owned data.
extern "C" void fn_801BF868(char* s)
{
    fn_801BF8F8(s);
    if (F(void*, s, 0x18)) {
        fn_801BAC74(F(void*, s, 0x18));
        F(void*, s, 0x18) = 0;
    }
    if (F(void*, s, 0x14)) {
        fn_801B91B0(F(void*, s, 0x14), 0);
        F(void*, s, 0x14) = 0;
    }
    F(int, s, 0x10) = 0;
    F(int, s, 0xc) = 0;
    if (F(int, s, 4) && F(void*, s, 0)) fn_801BAC74(F(void*, s, 0));
    F(void*, s, 0) = 0;
}
