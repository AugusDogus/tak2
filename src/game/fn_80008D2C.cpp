#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80345930[]; char* fn_802AB650(void*, void*); char* fn_802ABAD4(void*, int, const char*); void fn_802AB564(void*, void*, int); }
// Script: flag +0x25c of the caller (arg0 true) or of object arg1's named attachment.
extern "C" void fn_80008D2C(char* a, void* b) {
    int mine = fn_802AB650(a, b) != 0;
    char* o = fn_802AB650(a, b);
    int r = 0;
    char* self = F(char*, a, 0xc8);
    if (mine) {
        r = F(int, self, 0x25c);
    } else if (o) {
        char* x = fn_802ABAD4(F(void*, o, 0x80), 3, lbl_80345930);
        if (x && F(int, x, 0x25c)) r = 1;
    }
    fn_802AB564(a, b, r);
}
