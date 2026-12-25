#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void EzNode__Unlink(void*);
void Heap_Delete(void*);
extern char EzNode__vtable[];
}
extern "C" void EzNode__dtor(char* self, int flags) {
    F(void*, self, 0x10) = EzNode__vtable;
    EzNode__Unlink(self);
    if (flags & 1) Heap_Delete(self);
}
