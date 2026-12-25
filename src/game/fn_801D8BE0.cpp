#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); void fn_8025145C(void*, int); }
extern "C" void Protagonist__StartOBBChildList(char* a, int pa4) {
    int v = ts_PopInt(a, pa4);
    fn_8025145C(F(void*, a, 0xc8), v);
}
