#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80381058[]; extern char lbl_8037B960[]; void SurfaceType__Clear(void*); void Heap_Delete(void*); }
extern "C" void fn_80256DCC(char* self, int flags) {
    F(void*, self, 0x4) = lbl_80381058;
    SurfaceType__Clear(self);
    F(void*, self, 0x4) = lbl_8037B960;
    if (flags & 1) Heap_Delete(self);
}
