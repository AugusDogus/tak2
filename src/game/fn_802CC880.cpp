extern "C" { extern char lbl_80386BA0[]; void fn_802D2124(void* p, int a); void fn_802D6D6C(void* p, int a); void fn_802D9C94(void* p, int a); void fn_802CC374(void* o, int a); }
extern "C" void fn_802CC880(char* o, int a) {
    *(char**)(o + 0x10) = lbl_80386BA0;
    fn_802D2124(o + 0x68ac, 2);
    char* p1 = o + 0x636c;
    char* p2 = o + 0x5e2c;
    fn_802D6D6C(o + 0x66b4, 2);
    fn_802D2124(o + 0x6518, 2);
    fn_802D2124(p1, 2);
    fn_802D6D6C(o + 0x6174, 2);
    fn_802D2124(o + 0x5fd8, 2);
    fn_802D2124(p2, 2);
    fn_802D2124(o + 0x5c90, 2);
    fn_802D9C94(o + 0x2f20, 2);
    fn_802D9C94(o + 0x1b0, 2);
    fn_802D2124(o + 0x14, 2);
    fn_802CC374(o, a);
}
