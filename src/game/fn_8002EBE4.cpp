extern "C" {
extern char lbl_80347060[], lbl_8034706C[], lbl_8034707C[], lbl_80347094[], lbl_803470A0[], lbl_803470B0[], lbl_803470C0[], lbl_803470D0[], lbl_803470E0[], lbl_803470F0[], lbl_80347100[], lbl_80347110[];
extern float lbl_803475FC[], lbl_80347600[], lbl_80347604[], lbl_80347608[], lbl_8034760C[], lbl_80347610[], lbl_80347614[], lbl_80347618[], lbl_8034761C[], lbl_80347620[];
void fn_801CDC3C(char*, void*, const char*, int, float, float, float);  // describe float parameter
void fn_801CDC88(char*, void*, const char*, int, int, int, int);        // describe int parameter
}

// PinzTVillage AI parameter set: describe its fields (RotateSpeed .. HitsUntilDeath) with defaults
// and ranges.
extern "C" void fn_8002EBE4(char* s) {
    fn_801CDC3C(s, s + 0x24, lbl_80347060, -1, lbl_803475FC[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x28, lbl_8034706C, -1, lbl_80347608[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x2c, lbl_8034707C, -1, lbl_8034760C[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC88(s, s + 0x30, lbl_80347094, 1, 0, 10, -1);
    fn_801CDC3C(s, s + 0x34, lbl_803470A0, -1, lbl_80347608[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x38, lbl_803470B0, -1, lbl_80347608[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x3c, lbl_803470C0, -1, lbl_80347610[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x40, lbl_803470D0, -1, lbl_80347614[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x44, lbl_803470E0, -1, lbl_80347618[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x48, lbl_803470F0, -1, lbl_8034761C[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC3C(s, s + 0x4c, lbl_80347100, -1, lbl_80347620[0], lbl_80347600[0], lbl_80347604[0]);
    fn_801CDC88(s, s + 0x50, lbl_80347110, 0, 0, 0x14, -1);
}
