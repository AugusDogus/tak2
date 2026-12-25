#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80382A20[];
}
extern "C" void fn_8026B4CC(char* self, int flags) {
    F(void*, self, 0x24) = lbl_80382A20;
    if (flags & 1) Heap_Delete(self);
}
