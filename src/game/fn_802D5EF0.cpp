extern "C" { extern char lbl_80385A08[]; void fn_802CC34C(void* o); void fn_802D208C(void* p); void fn_802D6D08(void* p); void fn_802D2230(void* a, void* b); }
extern "C" char* fn_802D5EF0(char* o) {
    fn_802CC34C(o);
    *(char**)(o + 0x10) = lbl_80385A08;
    fn_802D208C(o + 0x14);
    { char* p = o + 0x1b0; int n = 7; do { fn_802D6D08(p); p += 0x1ec; } while (n-- != 0); }
    { char* a = o + 0x14; char* p = o + 0x1b0; int n = 8; do { fn_802D2230(a, p); p += 0x1ec; } while (--n != 0); }
    return o;
}
