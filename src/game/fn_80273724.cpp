extern "C" {
char* fn_8027342C(int);                  // first group for key
char* fn_8027345C(void);                 // next group
char* fn_802735E8(char*, int, int, int, int, int, int, int);   // first entry
char* fn_80273668(void);                 // next entry
int fn_802737C0(const char*, char*);     // compare name with entry
}
// Group (for key) holding an entry called name, 0 if none.
extern "C" char* fn_80273724(int key, const char* name)
{
    for (char* g = fn_8027342C(key); g; g = fn_8027345C())
        for (char* e = fn_802735E8(g, 0xfffd, 0, 0, 0, 0, 0, 0); e; e = fn_80273668())
            if (!fn_802737C0(name, e)) return g;
    return 0;
}
