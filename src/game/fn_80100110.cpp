#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char AttachedCamera__vtable[]; extern char lbl_80345390[]; void fn_801001A4(void*); void Heap_Delete(void*); }
extern "C" void AttachedCamera__dtor(char* self, int flags) {
    F(void*, self, 0xc) = AttachedCamera__vtable;
    fn_801001A4(self);
    F(void*, self, 0xc) = lbl_80345390;
    if (flags & 1) Heap_Delete(self);
}
