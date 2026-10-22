extern "C" {
char* fn_8027342C(int);                  // first record with key
char* fn_8027345C(void);                 // next
int fn_80273ED8(const char*, const char*);   // names equal
}
// Loaded texture set (key 0xc) whose name (+0x11) is name, 0 if none.
extern "C" char* fn_80273D64(const char* name)
{
    for (char* p = fn_8027342C(0xc); p; p = fn_8027345C())
        if (fn_80273ED8(name, p + 0x11)) return p;
    return 0;
}
