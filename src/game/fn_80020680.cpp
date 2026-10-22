#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

}

// Script (player): push that player's selected dinky character.
extern "C" void fn_80020680(char* a, void* b) {
    int r;
    if (fn_802AB650(a, b) == 0) r = F(int, F(char*, lbl_80404EDC, 0xdc), 0x20);
    else r = F(int, F(char*, lbl_80404EDC, 0xdc), 0x24);
    fn_802AB564(a, b, r);
}
