extern "C" {
extern char lbl_80388D18[];
void fn_802D7078(void*);
void fn_802D6604(void*, int);
void CMenuItem_dtor(void*, int);
}
extern "C" void CTextItem_dtor(char* o, int flags)
{
    *(char**)(o + 0x198) = lbl_80388D18;
    fn_802D7078(o);
    fn_802D6604(o + 0x1a0, 2);
    CMenuItem_dtor(o, flags);
}
