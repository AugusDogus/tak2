#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80384500[];
}
extern "C" void fn_802B1610(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80384500;
    if (flags & 1) Heap_Delete(self);
}
