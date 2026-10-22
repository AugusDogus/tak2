extern "C" {
extern char lbl_80389160[];
void fn_802D2C3C(void*);
void fn_802D259C(void*);
void fn_802D22FC(void*);
void fn_801BB9E0(void*);
void fn_802D2124(char* o, int flags)
{
    *(char**)(o + 0x198) = lbl_80389160;
    fn_802D2C3C(o);
    fn_802D259C(o);
    fn_802D22FC(o);
    if (*(void**)(o + 4)) fn_802D22FC(*(void**)(o + 4));
    if (flags & 1) fn_801BB9E0(o);
}
}
