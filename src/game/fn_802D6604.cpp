#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802D677C(void*);
void Heap_Delete(void*);
extern char lbl_803894B0[];
}
extern "C" void fn_802D6604(char* self, int flags) {
    F(void*, self, 0x8) = lbl_803894B0;
    fn_802D677C(self);
    if (flags & 1) Heap_Delete(self);
}
