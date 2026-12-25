extern "C" {
char* MemAlloc(int, int);
char* fn_80074A4C(char*, void*);
}
// Allocate (0xe0 bytes, 8-aligned) and construct the object.
extern "C" char* fn_80074978(void* a)
{
    char* p = MemAlloc(0xe0, 8);
    if (p) p = fn_80074A4C(p, a);
    return p;
}
