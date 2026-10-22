struct Rec { unsigned short id, id2; char* base; int used; int xc; unsigned active : 1; unsigned kind : 2; };
extern "C" {
char* fn_802735E8(Rec*, unsigned short, char*, int, unsigned short*, char**, int*, int*);   // first entry
char* fn_80273668(void);                 // next entry
void fn_802B7F5C(char*);                 // activate texture set
}
// Set the record's active bit and activate every texture set in it.
extern "C" void fn_802752C4(Rec* r, int on)
{
    if (!r) return;
    r->active = on;
    unsigned short kind;
    for (char* e = fn_802735E8(r, 0xfffe, 0, 0, &kind, 0, 0, 0); e; e = fn_80273668())
        if (kind == 0x82 || kind == 0x86) fn_802B7F5C(e);
}
