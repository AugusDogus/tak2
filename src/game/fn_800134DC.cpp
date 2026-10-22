#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, int); void fn_800939A8(void*, int); }
extern "C" void fn_800134DC(char* a, int pa4) {
    int v = fn_802AB650(a, pa4);
    fn_800939A8(F(void*, a, 0xc8), v);
}
