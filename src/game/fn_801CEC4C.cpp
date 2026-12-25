#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8037B8C0[];
}
extern "C" void fn_801CEC4C(char* self, int flags) {
    F(void*, self, 0x8) = lbl_8037B8C0;
    if (flags & 1) Heap_Delete(self);
}
