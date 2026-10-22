#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

int fn_8004E460(int);
}

// Script (id): push fn_8004E460(id), or 1 when everything is unlocked (+0xbc).
extern "C" void fn_80020628(char* a, void* b) {
    int r = fn_8004E460(fn_802AB650(a, b));
    if (F(int, lbl_80404EDC, 0xbc)) r = 1;
    fn_802AB564(a, b, r);
}
