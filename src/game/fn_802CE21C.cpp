extern "C" {
extern char lbl_80386770[];
void fn_802CC34C(void*);
void fn_802D6D08(void*);
void fn_802D208C(void*);
void fn_802CE2B4(void*, int);
void fn_802D2230(void*, void*);
}
extern "C" char* fn_802CE21C(char* o, int a)
{
    char* p = o + 0x204;
    fn_802CC34C(o);
    int n = 1;
    *(char**)(o + 0x10) = lbl_80386770;
    fn_802D6D08(o + 0x18);
    do {
        fn_802D208C(p);
        p += 0x19c;
    } while (n--);
    fn_802CE2B4(o, a);
    char* t = o + 0x18;
    p = o + 0x204;
    n = 2;
    do {
        fn_802D2230(t, p);
        p += 0x19c;
    } while (--n);
    return o;
}
