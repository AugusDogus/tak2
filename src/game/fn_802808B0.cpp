#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802809A0(void*);
void Heap_Delete(void*);
extern char lbl_80384470[];
}
extern "C" void fn_802808B0(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80384470;
    fn_802809A0(self);
    if (flags & 1) Heap_Delete(self);
}
