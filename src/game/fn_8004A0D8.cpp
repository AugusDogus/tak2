#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803727C0[];             // vtable
int fn_802CE2C4(void*);                // widget ctor
int CMenuItem_ctor(void*);                // page ctor (0x19c bytes)
void CMenuItem_AddChild(void*, void*);         // attach child
}

// Memory card screen constructor: base widget, vtable, the message dialog and all text pages,
// then attach every page to the root (+0x1a0).
extern "C" char* fn_8004A0D8(char* w) {
    fn_802CE2C4(w);
    F(char*, w, 0x198) = lbl_803727C0;
    fn_802CE2C4(w + 0xab0c);
    CMenuItem_ctor(w + 0x15618);
    CMenuItem_ctor(w + 0x157b4);
    CMenuItem_ctor(w + 0x15950);
    { char* p = w + 0x15aec; int n = 1; do { CMenuItem_ctor(p); p += 0x19c; } while (n-- != 0); }
    { char* p = w + 0x15e24; int n = 1; do { CMenuItem_ctor(p); p += 0x19c; } while (n-- != 0); }
    { char* p = w + 0x1615c; int n = 9; do { CMenuItem_ctor(p); p += 0x19c; } while (n-- != 0); }
    { char* p = w + 0x17174; int n = 9; do { CMenuItem_ctor(p); p += 0x19c; } while (n-- != 0); }
    { char* p = w + 0x1818c; int n = 9; do { CMenuItem_ctor(p); p += 0x19c; } while (n-- != 0); }
    { char* p = w + 0x191a4; int n = 9; do { CMenuItem_ctor(p); p += 0x19c; } while (n-- != 0); }
    CMenuItem_AddChild(w + 0x1a0, w + 0xab0c);
    CMenuItem_AddChild(w + 0x1a0, w + 0x15618);
    CMenuItem_AddChild(w + 0x1a0, w + 0x157b4);
    CMenuItem_AddChild(w + 0x1a0, w + 0x15950);
    int i;
    for (i = 0; i < 2; i++) {
        CMenuItem_AddChild(w + 0x1a0, w + 0x15aec + i * 0x19c);
        CMenuItem_AddChild(w + 0x1a0, w + 0x15e24 + i * 0x19c);
    }
    for (i = 0; i < 10; i++) {
        CMenuItem_AddChild(w + 0x1a0, w + 0x1615c + i * 0x19c);
        CMenuItem_AddChild(w + 0x1a0, w + 0x17174 + i * 0x19c);
        CMenuItem_AddChild(w + 0x1a0, w + 0x1818c + i * 0x19c);
        CMenuItem_AddChild(w + 0x1a0, w + 0x191a4 + i * 0x19c);
    }
    return w;
}
