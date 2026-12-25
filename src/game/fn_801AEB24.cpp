#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80379160[];
}
extern "C" void fn_801AEB24(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80379160;
    if (flags & 1) Heap_Delete(self);
}
