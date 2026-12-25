#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char gEvents[]; void CEventDispatcher_Send(char*, int, int, int, int); }
extern "C" void fn_8015124C(char* t, char* p) {
    if (!p) p = t + 0x80;
    if (p != F(char*, t, 0x4)) {
        F(char*, t, 0x4) = p;
        CEventDispatcher_Send(gEvents, 0x10010, 0, 0, 0);
    }
}
