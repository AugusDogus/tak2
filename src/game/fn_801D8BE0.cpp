#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int fn_802AB650(void*, int); void fn_8025145C(void*, int); }
extern "C" void fn_801D8BE0(char* a, int pa4) {
    int v = fn_802AB650(a, pa4);
    fn_8025145C(F(void*, a, 0xc8), v);
}
