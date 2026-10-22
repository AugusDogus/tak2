#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80368FD0[], lbl_80368FB0[], lbl_80368EE0[], lbl_80369078[];
void fn_801BAC74(char*);
void fn_801E44C8(char*, int);
}
// Destructor: vtables, free the waypoint chain, then the base.
extern "C" void fn_800899F8(char* o, int flags)
{
    F(char*, o, 0x190) = lbl_80368FD0;
    F(char*, o, 0x1ac) = lbl_80368FB0;
    F(char*, o, 0x4ac) = lbl_80368EE0;
    F(char*, o, 0x30) = lbl_80369078;
    if (F(char*, o, 0x7ac)) {
        char* next;
        do {
            char* n = F(char*, o, 0x7ac);
            next = F(char*, n, 0x14);
            fn_801BAC74(n);
            F(char*, o, 0x7ac) = next;
        } while (next);
    }
    fn_801E44C8(o, flags);
}
