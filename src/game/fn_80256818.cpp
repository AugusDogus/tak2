#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803810A8[]; void SurfacePairMap__Clear(void*); void GridBase__Destroy(void*, int); }
extern "C" void fn_80256818(char* p, int flags) {
    F(void*, p, 0x10) = lbl_803810A8;
    SurfacePairMap__Clear(p);
    GridBase__Destroy(p, flags);
}
