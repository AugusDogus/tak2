#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int ts_PopInt(void*, int); int fn_800939CC(void*, int); }
extern "C" void Fighter__SelectWeapon(char* a, int pa4) {
    int v = ts_PopInt(a, pa4);
    fn_800939CC(F(void*, a, 0xc8), v);
}
