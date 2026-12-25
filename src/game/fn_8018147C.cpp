#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Heap_Delete(void*);
extern char lbl_80373600[];
}
extern "C" void fn_8018147C(char* self, int flags) {
    F(void*, self, 0x0) = lbl_80373600;
    if (flags & 1) Heap_Delete(self);
}
