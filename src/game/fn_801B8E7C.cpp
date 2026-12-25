extern "C" { extern int lbl_8040560C; extern int* lbl_80405610; extern int gFileError; }
extern "C" int* FileHandle__AllocSlot() {
    for (int i = 0; i < lbl_8040560C; i++) {
        int* p = lbl_80405610 + i * 2;
        int busy = 1;
        if (*p == 0) busy = 0;
        if (!busy) return p;
    }
    gFileError = 4;
    return 0;
}
