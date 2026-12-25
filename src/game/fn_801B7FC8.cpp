#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { int MemFree(void*); int Archive__CloseBackingSource(void*); }
extern "C" void Archive__Close(char* e) {
    if (e) {
        int n = F(int, e, 0x20);
        if (n == 0) {
            if (F(void*, e, 0x1c)) { MemFree(F(void*, e, 0x1c)); F(int, e, 0x1c) = n; }
        } else {
            if (F(void*, e, 0x24)) MemFree(F(void*, e, 0x24));
            F(int, e, 0x24) = 0;
            F(int, e, 0x20) = 0;
            F(int, e, 0x1c) = 0;
        }
        Archive__CloseBackingSource(e);
    }
}
