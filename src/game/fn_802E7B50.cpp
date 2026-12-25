#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void Heap_DeleteArray(void* p); }
extern "C" void fn_802E7B50(char* p) {
    if (F(void*, p, 0x2c)) Heap_DeleteArray(F(void*, p, 0x2c));
    F(void*, p, 0x2c) = 0;
}
