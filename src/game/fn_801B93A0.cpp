extern "C" { extern int lbl_80405624; int DVDClose(void*); void fn_801B9B48(void*); }
extern "C" void fn_801B93A0(char* e) {
    lbl_80405624 = 0;
    DVDClose(e + 0x28);
    fn_801B9B48(e);
}
