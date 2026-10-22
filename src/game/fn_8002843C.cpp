#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8012A244(void*);
}

// Script (holder, object): 1 if the holder is in weapon mode 4 holding the object.
extern "C" void fn_8002843C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    char* t = fn_801D5FBC(a, b, 1);
    int r = 0;
    if (F(int, o, 0x32c) == 4) r = fn_8012A244(F(void*, o, 0x41c)) == t;
    fn_802AB564(a, b, r);
}
