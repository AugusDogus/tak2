#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80273A2C(void);                 // begin loading
void fn_802739E4(int);                  // load flags
void fn_80273A54(void);                 // end loading
void* fn_80273AA0(const char*, int, int);   // find resource
int fn_8018E650(char*, const char*, ...);   // sprintf
extern char* lbl_80404EDC;              // HUD
extern char lbl_8034F414[], lbl_8034F42C[], lbl_8034F444[], lbl_8034F460[], lbl_8034F47C[];
}

// Load the HUD resource set for a mode.
extern "C" void* fn_80055F20(void*, int mode) {
    F(int, lbl_80404EDC, 0x54b8) = mode;
    fn_80273A2C();
    fn_802739E4(8);
    void* r;
    switch (mode) {
    case 0:
    default: r = fn_80273AA0(lbl_8034F414, 0, 0); break;
    case 1: r = fn_80273AA0(lbl_8034F42C, 0, 0); break;
    case 2: r = fn_80273AA0(lbl_8034F444, 0, 0); break;
    case 4: r = fn_80273AA0(lbl_8034F460, 0, 0); break;
    case 8: r = fn_80273AA0(lbl_8034F47C, 0, 0); break;
    }
    fn_80273A54();
    F(void*, lbl_80404EDC, 0x54b4) = r;
    return r;
}
