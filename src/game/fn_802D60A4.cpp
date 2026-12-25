extern "C" { extern char lbl_803856B0[]; void fn_802D6110(void* o); void fn_802D5F78(void* o, int a); void CMenuItem_dtor(void* o, int a); }
extern "C" void fn_802D60A4(char* o, int a) {
    *(char**)(o + 0x198) = lbl_803856B0;
    fn_802D6110(o);
    fn_802D5F78(o + 0x4d4, 2);
    CMenuItem_dtor(o + 0x338, 2);
    CMenuItem_dtor(o + 0x19c, 2);
    CMenuItem_dtor(o, a);
}
