#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_801B93A0(int); int fn_801B7F34(int); }
extern "C" int Archive__CloseBackingSource(char* e) {
    int fl = F(int, e, 0);
    int f = fl & 1;
    if (f) {
        if (F(int, e, 8)) fn_801B93A0(F(int, e, 8));
        F(int, e, 8) = 0;
    } else if (fl & 2) {
        fn_801B7F34(F(int, e, 8));
        F(int, e, 8) = f;
    } else {
        F(int, e, 8) = 0;
    }
    return 1;
}
