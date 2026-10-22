// ppcdiff-run: PPC_POKE=0x80404EAC=0x92300000,0x80404F64=0x92400000,0x9240388c=0x92410000,0x9247cf18=0 PPC_RET=fn_8029F7FC=8 PPC_ARGS=a2=0,a3=8
// ppcdiff-run: PPC_POKE=0x80404EAC=0x92300000,0x80404F64=0x92400000,0x9240388c=0x92410000,0x9247cf18=0 PPC_RET=fn_8029F7FC=1 PPC_ARGS=a2=0,a3=0x14 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404EAC=0,0x80404F64=0x92400000,0x9240388c=0x92410000,0x9247cf18=0 PPC_ARGS=a2=0,a3=3
// ppcdiff-run: PPC_POKE=0x80404EAC=0,0x80404F64=0x92400000,0x9240388c=0x92410000,0x9247cf18=1 PPC_ARGS=a2=0,a3=3
// ppcdiff-run: PPC_POKE=0x80404EAC=0,0x80404F64=0x92400000,0x9240388c=0x92410000,0x9247cf18=0 PPC_ARGS=a2=0,a3=0xffffffff PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern void* lbl_80404EAC[2];            // item icons
extern void* lbl_80404EA0;              // icon resource
extern char* lbl_80404F64;              // game globals
extern float lbl_8039166C[];            // counter x
extern float lbl_8039167C[];            // counter y
extern const float lbl_8034E658[];
extern const float lbl_8034E65C[];
extern const float lbl_8034E660[];
extern const float lbl_8034E664[];
extern const float lbl_8034E668[];
extern const float lbl_8034E66C[];
int fn_8029F7FC(void*);                 // icon item id
int fn_8029F9D8(void*);                // free icon
void* fn_802A0348(void*, int, int, int, int, int, float, float, float, float);   // new icon
float fn_8004F3D0(int, float);          // screen x
float fn_8004F3E0(int, float);          // screen y
void fn_8004F538(int, unsigned short, int, int, unsigned int);   // counter text
}

// Show item `item` (or none if negative) in HUD slot `slot` with its counter.
extern "C" void fn_8004FADC(void*, int slot, int item, int count, int show) {
    int key = 0;
    int other = 0;
    if (lbl_80404EAC[slot]) {
        if ((unsigned int)(fn_8029F7FC(lbl_80404EAC[slot]) - 7) <= 2) fn_8004F538(slot, 0, 3, 0, 0);
        else fn_8004F538(slot, 0, 0, 0, 0);
        fn_8029F9D8(lbl_80404EAC[slot]);
        lbl_80404EAC[slot] = 0;
    }
    if (item >= 0 && !F(int, F(char*, lbl_80404F64, 0x388c), 0x6cf18)) {
        if ((unsigned int)(item - 7) <= 2) {
            key = 1;
            void* r = lbl_80404EA0;
            float x = fn_8004F3D0(slot, lbl_8039166C[3] - lbl_8034E658[0]);
            lbl_80404EAC[slot] = fn_802A0348(r, item, 0x4200, 0x2000, 0xffffff, 0xaa, x,
                                             fn_8004F3E0(slot, lbl_8039167C[3] - lbl_8034E65C[0]), lbl_8034E660[0], lbl_8034E660[0]);
        } else {
            other = 1;
            if (item == 0x14) {
                void* r = lbl_80404EA0;
                float x = fn_8004F3D0(slot, lbl_8039166C[0] - lbl_8034E664[0]);
                lbl_80404EAC[slot] = fn_802A0348(r, 0x14, 0x4200, 0x2000, 0xffffff, 0xaa, x,
                                                 fn_8004F3E0(slot, lbl_8039167C[0] - lbl_8034E668[0]), lbl_8034E660[0], lbl_8034E660[0]);
            } else {
                void* r = lbl_80404EA0;
                float x = fn_8004F3D0(slot, lbl_8039166C[0] - lbl_8034E66C[0]);
                lbl_80404EAC[slot] = fn_802A0348(r, item, 0x4200, 0x2000, 0xffffff, 0xaa, x,
                                                 fn_8004F3E0(slot, lbl_8039167C[0] - lbl_8034E668[0]), lbl_8034E660[0], lbl_8034E660[0]);
            }
        }
    }
    if (!F(volatile int, F(char*, lbl_80404F64, 0x388c), 0x6cf18)) {
        if (key) fn_8004F538(slot, count, 3, show, 0);
        if (other) {
            if (item == 0x14) fn_8004F538(slot, count, 0, show, 0x14);
            else fn_8004F538(slot, count, 0, show, 0);
        }
    }
    int* skip = &F(int, F(char*, lbl_80404F64, 0x388c), 0x6cf18);
    if (*skip) *skip = 0;
}
