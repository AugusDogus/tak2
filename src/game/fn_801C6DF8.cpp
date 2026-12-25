#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8037AEA8[];
}
extern "C" void fn_801C6DF8(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8037AEA8;
    if (flags & 1) Heap_Delete(self);
}
