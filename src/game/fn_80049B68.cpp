#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;               // front-end state (+0x54a4: save slot table)
extern int lbl_80404E94;
extern float lbl_8034DE28[];
extern char lbl_8034D10C[], lbl_8034D4AC[], lbl_8034D4E4[], lbl_8034D4FC[], lbl_8034D504[], lbl_8034D514[],
    lbl_8034D5C0[], lbl_8034D5F4[], lbl_8034D600[], lbl_8034D65C[], lbl_8034D670[], lbl_8034D29C[],
    lbl_8034D6E8[], lbl_8034D7E4[], lbl_8034D8BC[], lbl_8034DE10[];
int fn_8007487C(char*, int);
void fn_800743D4(char*);
void fn_802CEA2C(char*);
void fn_802CF558(char*, int);
void fn_802CDFF0(char*, char*);
void fn_802CED68(char*, char*);
void fn_802CE8B8(char*, char*, int);
void fn_802CF0E8(char*, int);
char* fn_802D6284(const char*, ...);
void fn_802D9ED8(char*);
void fn_802D8AF8(char*, float);
}

#define W (p + 0x10000 - 0x370c)
#define SLOTS() F(char*, lbl_80404EDC, 0x54a4)
#define FLAG F(int, lbl_80404F64, 0x3888)

// Memory card screen: info panel for card state `st` (sibling of fn_80046824, without the
// state-4 button setup; resets the card-busy flag).
extern "C" void fn_80049B68(char* p, int st) {
    int zero = 0;
    int a = fn_8007487C(SLOTS(), F(int, SLOTS(), 0x48));
    int s0 = fn_8007487C(SLOTS(), 0);
    int s1 = fn_8007487C(SLOTS(), 1);
    int sum = s0 + s1 + fn_8007487C(SLOTS(), 2);
    lbl_80404E94 = zero;
    switch (st) {
    case 10:
        fn_802CEA2C(W);
        fn_802CF558(W, 1);
        fn_802CDFF0(W, lbl_8034D10C);
        fn_802CED68(W, lbl_8034D4AC);
        fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        fn_802CF0E8(W, 0x201);
        break;
    case 1:
    case 8:
        a = fn_8007487C(SLOTS(), 0);
        fn_802CEA2C(W);
        fn_802CED68(W, fn_802D6284(lbl_8034D5C0, a, sum));
        fn_802D9ED8(p + 0x10000 - 0x356c);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        fn_802CF0E8(W, 0x201);
        fn_802CF558(W, 1);
        break;
    case 2:
        fn_802CEA2C(W);
        fn_802CDFF0(W, lbl_8034D504);
        fn_802CED68(W, lbl_8034D514);
        break;
    case 3:
        fn_802CEA2C(W);
        fn_802CF558(W, 1);
        fn_802CDFF0(W, lbl_8034D5F4);
        fn_802CED68(W, lbl_8034D600);
        F(int, p + 0x40000, 0x6648) = zero;
        fn_802CE8B8(W, lbl_8034D65C, 0x202);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        fn_802CF0E8(W, 0x80000002);
        break;
    case 9:
        fn_802CEA2C(W);
        F(int, p + 0x40000, 0x6648) = zero;
        fn_802CDFF0(W, lbl_8034D10C);
        fn_802CED68(W, lbl_8034D600);
        fn_802CE8B8(W, lbl_8034D65C, 0x202);
        fn_802CF558(W, 1);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        fn_802CF0E8(W, 0x80000002);
        break;
    case 4:
    case 5: {
        int n = 0; int lim = 3;
        fn_802CEA2C(W);
        fn_802CDFF0(W, lbl_8034DE10);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        fn_800743D4(SLOTS());
        for (int i = 0; i < 3; i++)
            if (F(int, SLOTS() + 0x60, i * 4) != 0) n++;
        if (n < lim) {
            fn_802CED68(W, fn_802D6284(lbl_8034D6E8, a, sum));
            fn_802D8AF8(p + 0x10000 + 0x2574, lbl_8034DE28[0]);
        } else {
            fn_802CED68(W, fn_802D6284(lbl_8034D7E4, a, sum));
        }
        fn_802CE8B8(W, lbl_8034D4E4, 0x100);
        fn_802CF558(W, 1);
        fn_802CF0E8(W, 0x201);
        break;
    }
    case 6:
        fn_802CEA2C(W);
        fn_802CDFF0(W, lbl_8034D10C);
        fn_802CED68(W, lbl_8034D8BC);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        if (F(int, p + 0x40000, 0x6648)) {
            if (FLAG) fn_802CE8B8(W, lbl_8034D4E4, 0x128);
            else fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        } else {
            fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        }
        fn_802CF558(W, 1);
        fn_802CF0E8(W, 0x201);
        break;
    case 7:
        fn_802CEA2C(W);
        fn_802CF558(W, 1);
        fn_802CDFF0(W, lbl_8034D10C);
        fn_802CED68(W, lbl_8034D670);
        fn_802CE8B8(W, lbl_8034D29C, 0x214);
        fn_802CE8B8(W, lbl_8034D4E4, 0x80000002);
        fn_802CE8B8(W, lbl_8034D4FC, 0x201);
        fn_802CF0E8(W, 0x201);
        break;
    default:
        fn_802D9ED8(p + 0x10000 - 0x356c);
        fn_802CED68(W, fn_802D6284(lbl_8034D5C0, a, sum));
        break;
    }
}
