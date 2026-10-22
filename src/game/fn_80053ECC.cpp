extern "C" {
extern char lbl_8034F3C0[], lbl_8034F3D8[], lbl_8034F3F0[];
void fn_80053C10(void*, const char*);
void fn_80053C60(void*, const char*);
void fn_8029B6DC(int, int, int, int, int);
}

// Load the particle data and enable all effect layers.
extern "C" void fn_80053ECC(void* h) {
    fn_80053C10(h, lbl_8034F3C0);
    fn_80053C60(h, lbl_8034F3D8);
    fn_80053C60(h, lbl_8034F3F0);
    fn_8029B6DC(1, 1, 1, 1, 1);
}
