#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80372280[];             // vtable
int fn_802CE2C4(void*);                // widget ctor
int fn_802C8158(void*);                // item ctor (0x540 bytes)
void CMenuItem_AddChild(void*, void*);         // attach child
}

// Screen constructor: base widget, vtable, dialog (+0xab0c) and two items, attached to the root.
extern "C" char* fn_8004C8A4(char* w) {
    fn_802CE2C4(w);
    F(char*, w, 0x198) = lbl_80372280;
    fn_802CE2C4(w + 0xab0c);
    { char* p = w + 0x15618; int n = 1; do { fn_802C8158(p); p += 0x540; } while (n-- != 0); }
    CMenuItem_AddChild(w + 0x1a0, w + 0xab0c);
    CMenuItem_AddChild(w + 0x1a0, w + 0x15618);
    CMenuItem_AddChild(w + 0x1a0, w + 0x15b58);
    return w;
}
