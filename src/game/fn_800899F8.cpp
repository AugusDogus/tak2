#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80368FD0[], lbl_80368FB0[], lbl_80368EE0[], CExploder__vtable[];
int MemFree(char*);
void CMover__dtor(char*, int);
}
// Destructor: vtables, free the waypoint chain, then the base.
extern "C" void CExploder__dtor(char* o, int flags)
{
    F(char*, o, 0x190) = lbl_80368FD0;
    F(char*, o, 0x1ac) = lbl_80368FB0;
    F(char*, o, 0x4ac) = lbl_80368EE0;
    F(char*, o, 0x30) = CExploder__vtable;
    if (F(char*, o, 0x7ac)) {
        char* next;
        do {
            char* n = F(char*, o, 0x7ac);
            next = F(char*, n, 0x14);
            MemFree(n);
            F(char*, o, 0x7ac) = next;
        } while (next);
    }
    CMover__dtor(o, flags);
}
