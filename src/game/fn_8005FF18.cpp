#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80274C38(int, int);
// Release the element's texture set.
extern "C" void fn_8005FF18(char* s)
{
    if (F(int, s, 0x14e4)) {
        fn_80274C38(F(int, s, 0x14e4), 0);
        F(int, s, 0x14e4) = 0;
    }
}
