#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char* lbl_80404EDC;               // front-end state (+0xac screen)
extern F32 lbl_8039125C[], lbl_8039123C[], lbl_8039121C[];   // per-item layout tables
extern F32 lbl_8034CF28[], lbl_8034CF2C[], lbl_8034CF30[], lbl_8034CF34[], lbl_8034CF38[], lbl_8034CF48[], lbl_8034CF4C[], lbl_8034CF50[], lbl_8034CF54[], lbl_8034CF58[], lbl_8034CF5C[], lbl_8034CF60[], lbl_8034CF64[], lbl_8034CF68[], lbl_8034CF6C[], lbl_8034CF70[], lbl_8034CF74[], lbl_8034CF78[], lbl_8034CF7C[], lbl_8034CF80[], lbl_8034CF84[], lbl_8034CF88[], lbl_8034CF8C[], lbl_8034CF90[], lbl_8034CF94[], lbl_8034CF98[], lbl_8034CF9C[], lbl_8034CFA0[], lbl_8034CFA4[], lbl_8034CFA8[], lbl_8034CFAC[], lbl_8034CFB0[], lbl_8034CFB4[], lbl_8034CFB8[], lbl_8034CFBC[], lbl_8034CFC0[], lbl_8034CFC4[], lbl_8034CFC8[], lbl_8034CFCC[], lbl_8034CFD0[];
int fn_802D2358(char*);                  // number of items
char* fn_8003DC0C(char*, int);           // first item
void fn_802D24E4(char*, char*, int, int, int, int);   // widget from texture bank entry
void fn_802D32EC(char*, float, float, float, float);   // colour
float fn_802D2388(void);                 // screen width
float fn_802D84D0(char*);
float fn_802D4064(char*);                // widget height
float fn_802D405C(char*);                // widget width
void fn_802D3198(char*, float);
void fn_802D31A0(char*, float);
void fn_802D30A8(char*, float, float);
void fn_802D3004(char*, float, float);   // position
void fn_802D89C8(char*, float, float, float, float, float);
void fn_802D8B30(char*, float, float);
void fn_802D3EB8(char*);
void fn_802D3ED8(char*, int, int, int, int);
void fn_802D309C(char*, float, float);   // scale
void fn_802D30D4(char*);
void fn_802D31F4(char*, int);            // flags
void fn_802D30C8(char*, float, float);
void fn_802D3848(char*, float, float, float, float);
}

// Menu screen: vptr at +8, vtable entry 0x28 returns the texture bank. Menu item widget: vptr at +0x198, entry 0x330 returns the next item.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(char*, o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(char*, o, vo), (d) + 4)
#define BANK() VFN(char*, (char*), p, 8, 0x28)(VTHIS(p, 8, 0x28))

#define K(n) lbl_8034##n[0]

// Extras menu update: for every item widget (up to the item count) lay out its text sprite (+0x388),
// icon (+0x19c) and badge (+0x524) for the current screen: above screen 0 a fixed list layout from
// the per-item tables, on screen 0 a per-index placement (indices 0..4).
extern "C" void fn_80042E44(char* p) {
    int i = 0;
    char* menu = p + 0x10;
    int n = fn_802D2358(menu);
    char* cur = fn_8003DC0C(menu, 0);
    if (i >= n) return;
    float f29 = K(CF38);
    for (; i < n; i++) {
        if (cur) {
            char *W1, *W2, *A, *B;
            if (F(S32, lbl_80404EDC, 0xac) > 0) {
                W1 = cur + 0x388;
                W2 = cur + 0x19c;
                char* W3 = cur + 0x524;
                B = W2;
                fn_802D24E4(W1, BANK(), 0x12345678, 0, 1, 1);
                float one = K(CF28);
                fn_802D32EC(W1, one, one, one, one);
                fn_802D3198(W1, fn_802D2388() * K(CF2C));
                fn_802D31A0(W1, K(CF30));
                fn_802D30A8(W1, lbl_8039125C[i] + K(CF34), lbl_8039123C[i]);
                float f31 = (float)i * K(CF48) + K(CF4C);
                fn_802D3004(cur + 0x6c0, f29, f31);
                fn_802D89C8(W2, K(CF50), K(CF54), K(CF28), K(CF28), K(CF28));
                float w2 = fn_802D84D0(W2) * K(CF58);
                fn_802D3004(W2, w2, fn_802D4064(W1) * K(CF5C));
                fn_802D30A8(W2, K(CF60) - lbl_8039125C[i], K(CF64));
                fn_802D32EC(W2, K(CF68), K(CF6C), K(CF70), K(CF74));
                fn_802D8B30(W2, K(CF78), K(CF7C));
                fn_802D3EB8(W2);
                fn_802D24E4(W3, BANK(), 0x26, 0, 1, 1);
                fn_802D309C(W3, K(CF80), K(CF80));
                fn_802D30D4(W3);
                fn_802D31F4(W3, 0x3000);
                fn_802D3004(W3, f29, f31);
                fn_802D30C8(W3, K(CF84), K(CF84));
                fn_802D30A8(W3, lbl_8039121C[i], lbl_8039123C[i] + K(CF88));
                fn_802D3848(W3, K(CF28), K(CF28), K(CF74), K(CF74));
                fn_802D32EC(W3, K(CF74), K(CF74), K(CF74), K(CF80));
            } else {
                switch (i) {
                case 0:
                default:
                    W1 = cur + 0x388; W2 = cur + 0x19c; A = W1; B = W2;
                    fn_802D24E4(W1, BANK(), 7, 0, 1, 1);
                    fn_802D3004(cur + 0x6c0, K(CF8C), K(CF90));
                    fn_802D30A8(W2, K(CF94), K(CF98));
                    break;
                case 1:
                    W1 = cur + 0x388; W2 = cur + 0x19c; A = W1; B = W2;
                    fn_802D24E4(W1, BANK(), 7, 0, 1, 1);
                    fn_802D3848(W1, K(CF74), K(CF28), K(CF28), K(CF74));
                    fn_802D3004(cur + 0x6c0, K(CF9C), K(CF90));
                    fn_802D30A8(W2, K(CFA0), K(CF98));
                    break;
                case 2:
                    W1 = cur + 0x388; W2 = cur + 0x19c; A = W1; B = W2;
                    fn_802D24E4(W1, BANK(), 5, 0, 1, 1);
                    fn_802D3848(W1, K(CF74), K(CF28), K(CF28), K(CF74));
                    fn_802D3004(cur + 0x6c0, K(CFA4), K(CFA8));
                    fn_802D30A8(W2, K(CFAC), K(CF98));
                    break;
                case 3:
                    W1 = cur + 0x388; W2 = cur + 0x19c; A = W1; B = W2;
                    fn_802D24E4(W1, BANK(), 3, 0, 1, 1);
                    fn_802D3004(cur + 0x6c0, K(CFB0), K(CFB4));
                    fn_802D30A8(W2, K(CFB8), K(CFBC));
                    goto common;
                case 4:
                    W1 = cur + 0x388; W2 = cur + 0x19c; A = W1; B = W2;
                    fn_802D24E4(W1, BANK(), 5, 0, 1, 1);
                    fn_802D3004(cur + 0x6c0, K(CFC0), K(CFA8));
                    fn_802D30A8(W2, K(CFC4), K(CF98));
                    break;
                }
            common:
                fn_802D32EC(A, K(CF74), K(CF74), K(CF74), K(CF74));
                fn_802D3198(A, fn_802D405C(A) * K(CFC8));
                fn_802D89C8(B, K(CFCC), K(CF54), K(CF28), K(CF28), K(CF28));
                fn_802D32EC(B, K(CF68), K(CF6C), K(CF70), K(CF74));
                fn_802D8B30(B, K(CFD0), K(CF7C));
                fn_802D3ED8(B, 1, 0xff, 2, 2);
            }
            fn_802D309C(B, K(CF28), K(CF80));
            cur = VFN(char*, (char*), cur, 0x198, 0x330)(VTHIS(cur, 0x198, 0x330));
        }
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=1,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=3,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=5,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=6,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=0,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=2,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x2
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=5,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=7,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=4,fn_8003DC0C=0x92100000 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_802D2358=5,fn_8003DC0C=0 PPC_VRET=0x92500000 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=1 PPC_RET=fn_802D2358=3,fn_8003DC0C=0x92600000 PPC_VRET=0x92600000
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=0 PPC_RET=fn_802D2358=7,fn_8003DC0C=0x92600000 PPC_VRET=0x92600000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=0 PPC_RET=fn_802D2358=2,fn_8003DC0C=0 PPC_VRET=0
// ppcdiff-run: PPC_POKE=0x80404EDC=0x92300000,0x923000ac=2 PPC_RET=fn_802D2358=0,fn_8003DC0C=0x92600000
