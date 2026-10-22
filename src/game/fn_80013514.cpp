#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, int); void fn_800939CC(void*, int); }
extern "C" void fn_80013514(char* a, int pa4) {
    int v = fn_802AB650(a, pa4);
    fn_800939CC(F(void*, a, 0xc8), v);
}
