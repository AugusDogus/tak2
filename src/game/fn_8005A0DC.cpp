#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3DB4(void*);
extern "C" void fn_802D3E30(void*);
extern "C" void fn_8005A0DC(char* s, int on)
{
    F(int, s, 0x6b0c) = on;
    if (on) {
        fn_802D3DB4(s + 0x43c4);
        fn_802D3DB4(s + 0x45b0);
    } else {
        fn_802D3E30(s + 0x43c4);
        fn_802D3E30(s + 0x45b0);
    }
}
