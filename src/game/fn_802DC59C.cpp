#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80389A38[];
}
extern "C" void fn_802DC59C(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80389A38;
    if (flags & 1) Heap_Delete(self);
}
