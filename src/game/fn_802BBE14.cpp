// ppcdiff-run: PPC_ARGS=a2=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802BC868(char*);
void fn_802BC950(char*);
extern char* lbl_804058E4;
int fn_802C0240(int);
}

// Fill the 0x70-byte channel records at o+0x40c from the entries at p+6 (0x28 bytes each, count at
// p+4); the record count goes to o+0x408. a/b/c carry first-entry defaults that later entries lose.
extern "C" char* fn_802BBE14(char* o, char* p, int flag, int arg4) {
    fn_802BC868(o);
    int n = 0;      // records written
    int hdr = 0;    // header counter (+0x14 = hdr + 4)
    int ok = 0;     // successful entries (+4)
    int k = 0;
    int a = 0xa, b = 5, c;
    int count = F(unsigned char, p, 4);
    char* R = o + 0x40c;
    char* e = p + 6;
    if (count == 0) {
        F(int, R, 0) = 0xff; F(int, R, 4) = 0xff; F(int, R, 0x14) = 4; F(int, R, 0x28) = 0xf;
        F(int, R, 0x2c) = 0xa; F(int, R, 0x4c) = 7; F(int, R, 0x50) = 5; F(char, R, 0x60) = 1;
        F(int, R, 0x64) = 0; F(int, R, 8) = 4; F(int, R, 0xc) = 0; F(int, R, 0x10) = 1;
        F(int, R, 0x68) = 0; F(int, R, 0x6c) = 0; F(int, R, 0x20) = 0xf; F(int, R, 0x24) = 0xf;
        F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
        F(int, R, 0x40) = 0; F(int, R, 0x44) = 7; F(int, R, 0x48) = 7;
        F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0;
        n = 1;
        R += 0x70;
    } else {
        for (; count != 0; count--) {
            F(int, R, 0xc) = k;
            if ((F(unsigned char, e, 7) & 2) && flag != 0) {
                F(int, R, 0x10) = 0;
                F(int, R, 0x14) = 1;
            } else {
                F(int, R, 0x10) = 1;
                F(int, R, 0x14) = hdr + 4;
                hdr++;
            }
            c = 8;
            if (fn_802C0240(F(unsigned short, e, 0))) {
                char* N = R + 0x70;
                F(int, N, 0xc) = F(int, R, 0xc);
                F(int, N, 0x10) = F(int, R, 0x10);
                F(int, N, 0x14) = F(int, R, 0x14);
                F(int, N, 0x18) = F(int, R, 0x18);
                F(int, N, 0x1c) = F(int, R, 0x1c);
                F(int, R, 0x2c) = c;
                F(int, R, 0x50) = b;
                c = 2;
                b = 1;
                F(int, R, 0) = k;
                F(int, R, 4) = ok;
                ok++;
                n++;
                F(int, R, 8) = 4;
                F(int, R, 0x68) = 0; F(int, R, 0x6c) = 0;
                F(int, R, 0x20) = 0xf; F(int, R, 0x24) = 0xf; F(int, R, 0x28) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0;
                F(char, R, 0x3c) = 1; F(int, R, 0x40) = 1;
                F(int, R, 0x44) = 7; F(int, R, 0x48) = 7; F(int, R, 0x4c) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0;
                F(char, R, 0x60) = 1; F(int, R, 0x64) = 1;
                R = N;
            }
            F(int, R, 0) = k;
            F(int, R, 4) = ok;
            F(int, R, 8) = 4;
            F(int, R, 0x68) = 0;
            F(int, R, 0x6c) = 0;
            switch (F(unsigned char, e, 2)) {
            case 1:
                F(int, R, 0x20) = a; F(int, R, 0x24) = c; F(int, R, 0x28) = 9; F(int, R, 0x50) = b;
                F(char, R, 0x60) = 1; F(int, R, 0x64) = 0; F(int, R, 0x2c) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
                F(int, R, 0x40) = 0; F(int, R, 0x44) = 7; F(int, R, 0x48) = 7; F(int, R, 0x4c) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0;
                break;
            case 2:
                F(int, R, 0x2c) = c; F(int, R, 0x48) = 4; F(int, R, 0x64) = 0;
                F(int, R, 0x20) = 0xf; F(int, R, 0x24) = 0xf; F(int, R, 0x28) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
                F(int, R, 0x40) = 0; F(int, R, 0x44) = 7; F(int, R, 0x4c) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0; F(char, R, 0x60) = 1;
                break;
            case 3:
                F(int, R, 0x24) = c; F(int, R, 0x28) = a; F(int, R, 0x48) = 4; F(int, R, 0x4c) = b;
                F(int, R, 0x64) = 0; F(int, R, 0x20) = 0xf; F(int, R, 0x2c) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
                F(int, R, 0x40) = 0; F(int, R, 0x44) = 7; F(int, R, 0x50) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0; F(char, R, 0x60) = 1;
                break;
            case 4:
                F(int, R, 0x20) = a; F(int, R, 0x24) = c; F(int, R, 0x28) = 0xe; F(int, R, 0x50) = b;
                F(int, R, 0x64) = 0; F(int, R, 0x68) = 0x1d; F(int, R, 0x2c) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
                F(int, R, 0x40) = 0; F(int, R, 0x44) = 7; F(int, R, 0x48) = 7; F(int, R, 0x4c) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0; F(char, R, 0x60) = 1;
                break;
            case 5:
                F(int, R, 0x2c) = c; F(int, R, 0x50) = 6; F(int, R, 0x64) = 0;
                F(int, R, 0x20) = 0xf; F(int, R, 0x24) = 0xf; F(int, R, 0x28) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
                F(int, R, 0x40) = 0; F(int, R, 0x6c) = 0x1d;
                F(int, R, 0x44) = 7; F(int, R, 0x48) = 7; F(int, R, 0x4c) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0; F(char, R, 0x60) = 1;
                break;
            case 7:
                F(int, R, 0x20) = a; F(int, R, 0x28) = c; F(int, R, 0x48) = 4; F(int, R, 0x4c) = b;
                F(int, R, 0x50) = 7; F(int, R, 0x64) = 0; F(int, R, 0x24) = 0xf; F(int, R, 0x2c) = 0xf;
                F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0; F(char, R, 0x3c) = 1;
                F(int, R, 0x40) = 0; F(int, R, 0x44) = 7;
                F(int, R, 0x54) = 0; F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0; F(char, R, 0x60) = 1;
                break;
            }
            n++;
            ok++;
            k++;
            R += 0x70;
            e += 0x28;
            a = 0;
            b = 0;
        }
    }
    F(int, R, 0x28) = 0xf; F(char, R, 0x3c) = 1; F(char, R, 0x60) = 1; F(int, R, 0x20) = 0xf;
    F(int, R, 0x24) = 0xf; F(int, R, 0x64) = 0; F(int, R, 4) = 0xff; F(int, R, 0x14) = 4;
    F(int, R, 0x6c) = 0x1c; F(int, R, 0x4c) = 6; F(int, R, 0x50) = 7; F(int, R, 0) = 0xff;
    F(int, R, 8) = 4; F(int, R, 0xc) = k; F(int, R, 0x10) = 1; F(int, R, 0x68) = 0;
    F(int, R, 0x2c) = 0; F(int, R, 0x30) = 0; F(int, R, 0x34) = 0; F(int, R, 0x38) = 0;
    F(int, R, 0x40) = 0; F(int, R, 0x44) = 7; F(int, R, 0x48) = 0; F(int, R, 0x54) = 0;
    F(int, R, 0x58) = 0; F(int, R, 0x5c) = 0;
    F(char, o, 0x408) = n + 1;
    F(char, o, 0x409) = k;
    F(char, o, 0x40a) = 1;
    F(int, o, 0xb0c) = F(int, lbl_804058E4, 0x34);
    F(int, o, 0xb10) = arg4;
    fn_802BC950(o);
    return o;
}
