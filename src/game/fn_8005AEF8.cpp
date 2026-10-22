#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3E3C(void*);
// Reset the results-screen state and hide three of its sprites.
extern "C" void fn_8005AEF8(char* s)
{
    F(int, s, 0x6cf14) = 0;
    fn_802D3E3C(s + 0x27068);
    fn_802D3E3C(s + 0x273a0);
    fn_802D3E3C(s + 0x27204);
}
