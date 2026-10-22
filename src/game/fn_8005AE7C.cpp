#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3E3C(void*);
// Hide the help-icon banner and allow it to be shown again.
extern "C" void fn_8005AE7C(char* s)
{
    F(int, s, 0x2753c) = 0;
    fn_802D3E3C(s + 0x27540);
}
