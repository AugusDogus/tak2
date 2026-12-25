#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_8036DB90[];
}
extern "C" void fn_8012AA20(char* self, int flags) {
    F(void*, self, 0x4) = lbl_8036DB90;
    if (flags & 1) Heap_Delete(self);
}
