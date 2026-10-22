extern "C" {
extern char lbl_80385E90[];
void fn_802CD674(void*);
void fn_802D6D08(void*);
void fn_802C8158(void*);
void fn_802D2230(void*, void*);
}
extern "C" char* fn_802D04E0(char* o)
{
    char* a = o + 0x5c80;
    fn_802CD674(o);
    char* b = o + 0x5e6c;
    char* c = o + 0x1a0;
    *(char**)(o + 0x198) = lbl_80385E90;
    fn_802D6D08(a);
    fn_802C8158(b);
    fn_802D2230(c, a);
    fn_802D2230(c, b);
    return o;
}
