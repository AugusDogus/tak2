struct Rec { unsigned short id, id2; char* base; int used; int xc; unsigned active : 1; unsigned kind : 2; };
extern "C" {
char* Database__FindObjectByType(Rec*, unsigned short, char*, int, unsigned short*, char**, int*, int*);   // first entry
char* fn_80273668(void);                 // next entry
void TextureSet__SetPersistent(char*);                 // activate texture set
}
// Set the record's active bit and activate every texture set in it.
extern "C" void Database__SetPersistent(Rec* r, int on)
{
    if (!r) return;
    r->active = on;
    unsigned short kind;
    for (char* e = Database__FindObjectByType(r, 0xfffe, 0, 0, &kind, 0, 0, 0); e; e = fn_80273668())
        if (kind == 0x82 || kind == 0x86) TextureSet__SetPersistent(e);
}
