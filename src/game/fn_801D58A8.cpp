#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8037B9A0[];
}
extern "C" void fn_801D58A8(char* self, int flags) {
    F(void*, self, 0x24) = lbl_8037B9A0;
    if (flags & 1) Heap_Delete(self);
}
