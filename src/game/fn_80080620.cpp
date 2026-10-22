extern "C" {
char* fn_801BA0CC(int, int);
char* fn_80080EC4(char*, void*);
}
// Allocate (0x54 bytes, 8-aligned) and construct the object.
extern "C" char* fn_80080620(void* a)
{
    char* p = fn_801BA0CC(0x54, 8);
    if (p) p = fn_80080EC4(p, a);
    return p;
}
