#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3DB4(void*);
extern "C" void fn_802D3E30(void*);
extern "C" void fn_8005A038(char* s, int on)
{
    F(int, s, 0x6b08) = on;
    if (on)
        fn_802D3DB4(s + 0x41d8);
    else
        fn_802D3E30(s + 0x41d8);
}
