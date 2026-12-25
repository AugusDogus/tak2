#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80344EA0[];
}
extern "C" void fn_80004328(char* self, int flags) {
    F(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) Heap_Delete(self);
}
