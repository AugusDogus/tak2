extern "C" {
char* fn_8027342C(int);
char* fn_8027345C(void);
void Database__UnloadType(char*);
}
// Unregister every object of type 0x14.
extern "C" void fn_801C0320(void)
{
    for (char* o = fn_8027342C(0x14); o; o = fn_8027345C()) Database__UnloadType(o);
}
