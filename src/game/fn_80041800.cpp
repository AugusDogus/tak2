extern "C" {
extern char* lbl_80404EDC;              // HUD
extern char lbl_8034CD10[];             // "srbf_beg"
extern char lbl_8034CD1C[];             // "hubdink"
extern char lbl_8034CD24[];             // "UndDoor"
extern char lbl_8034CD2C[];             // "pulfingr"
extern char lbl_8034CD38[];             // "chknboth"
int fn_80054FD4(void*, const char*);   // cutscene seen?
}

// 1 if any of the first group of cutscenes has been seen.
extern "C" int fn_80041800(void) {
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034CD10)) return 1;
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034CD1C)) return 1;
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034CD24)) return 1;
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034CD2C)) return 1;
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034CD38)) return 1;
    return 0;
}
