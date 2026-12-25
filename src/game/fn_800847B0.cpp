#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8036E710[];
}
extern "C" void fn_800847B0(char* self, int flags) {
    F(void*, self, 0x48) = lbl_8036E710;
    if (flags & 1) Heap_Delete(self);
}
