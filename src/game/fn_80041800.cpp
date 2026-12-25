extern "C" {
extern char* gGame;              // HUD
extern char lbl_8034CD10[];             // "srbf_beg"
extern char lbl_8034CD1C[];             // "hubdink"
extern char lbl_8034CD24[];             // "UndDoor"
extern char lbl_8034CD2C[];             // "pulfingr"
extern char lbl_8034CD38[];             // "chknboth"
int CPersistentData_GetInt(void*, const char*);   // cutscene seen?
}

// 1 if any of the first group of cutscenes has been seen.
extern "C" int fn_80041800(void) {
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD10)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD1C)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD24)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD2C)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD38)) return 1;
    return 0;
}
