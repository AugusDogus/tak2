extern "C" {
char* fn_801BF4E4(char*);                // stream ctor
int fn_801BF63C(char*, const char*, int, int);
void fn_801BF510(char*, int);            // stream dtor
}
// new resource stream opened on name (0 if it cannot be opened)
extern "C" char* fn_801BF5C4(const char* name, int mode, int c)
{
    char* s = fn_801BF4E4((char*)operator new(0x20));
    if (s && !fn_801BF63C(s, name, mode, c)) {
        fn_801BF510(s, 3);
        return 0;
    }
    return s;
}
