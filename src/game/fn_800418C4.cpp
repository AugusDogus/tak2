extern "C" {
extern char* gGame;              // HUD
extern char lbl_8034CD44[];             // "deadburi"
extern char lbl_8034CD50[];             // "sprtwrld"
extern char lbl_8034CD5C[];             // "coconut"
extern char lbl_8034CD64[];             // "gtsnwbrd"
extern char lbl_8034CD70[];             // "tlocapr"
extern char lbl_8034CD78[];             // "Final"
int CPersistentData_GetInt(void*, const char*);   // cutscene seen?
}

// 1 if any of the second group of cutscenes has been seen.
extern "C" int fn_800418C4(void) {
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD44)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD50)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD5C)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD64)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD70)) return 1;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034CD78)) return 1;
    return 0;
}
