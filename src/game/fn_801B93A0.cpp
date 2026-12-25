extern "C" { extern int gFileError; int DVDClose(void*); void DvdFile__Destroy(void*); }
extern "C" void fn_801B93A0(char* e) {
    gFileError = 0;
    DVDClose(e + 0x28);
    DvdFile__Destroy(e);
}
