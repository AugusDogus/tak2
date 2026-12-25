#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); void fn_800939A8(void*, int); }
extern "C" void Fighter__AddWeapon(char* a, int pa4) {
    int v = ts_PopInt(a, pa4);
    fn_800939A8(F(void*, a, 0xc8), v);
}
