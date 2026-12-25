#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80379BC0[];
}
extern "C" void fn_801B768C(char* self, int flags) {
    F(void*, self, 0x10) = lbl_80379BC0;
    if (flags & 1) Heap_Delete(self);
}
