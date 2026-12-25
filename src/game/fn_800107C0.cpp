#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gEvents[];           // message dispatcher
int ts_PopInt(void*, void*);
void CEventDispatcher_Register(void*, void*, int);
}

// Script: register the caller's message receiver (base at +0x194) for class 0x20000 and store
// arg0 at +0x370.
extern "C" void ListenForEvents(char* a, void* b) {
    int v = ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    CEventDispatcher_Register(gEvents, self ? self + 0x194 : 0, 0x20000);
    F(int, self, 0x370) = v;
}
