#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80380A34[], lbl_80380A38[];
extern unsigned lbl_80407058[1];
extern unsigned lbl_80407054[1];
void fn_801BDB9C(void*, int, float);
void fn_801BE7D0(void*, void*, int, float);
void fn_801BDA74(void*, void*, int);
void fn_801BDB48(void*, int, float);
}
static inline int Active(unsigned f, unsigned m1)
{
    int r = 0;
    if ((f & m1) == 0)
        if (f & lbl_80407054[0])
            r = 1;
    return r;
}
extern "C" void fn_8024F700(char* o, int k, int flag)
{
    unsigned m1 = lbl_80407058[0];
    int act = Active(F(unsigned, F(char*, o, 0x3c), 4), m1);
    if (!act) {
        char* en = F(char*, o, 0x3c);
        if (Active(F(unsigned, en, 0x70), m1)) {
            fn_801BDB9C(F(char*, o, 0xc) + 0x28, k % 7, F(float, o, 0x178) * F(float, o, 0x18) * F(float, en, 0x68));
            k++;
        }
    }
    for (int i = 1; i < F(int, o, 8); i++) {
        int c = k % 7;
        int drew = 0;
        char* E = F(char*, o, 0x3c);
        unsigned m = lbl_80407058[0];
        int pa = Active(F(unsigned, E + (i - 1) * 0x6c, 4), m);
        if (pa) {
            int ca = Active(F(unsigned, E + i * 0x6c, 4), m);
            if (!ca) {
                int draw = 0;
                if (i == F(int, o, 8) - 1)
                    draw = 1;
                else if (Active(F(unsigned, E + (i + 1) * 0x6c, 4), m))
                    draw = 1;
                if (draw) {
                    fn_801BDB9C(F(char*, o, 0xc) + i * 0x34 + 0x28, c, F(float, o, 0x178) * F(float, o, 0x18) * F(float, E + i * 0x6c, 0x68));
                    drew = 1;
                }
            }
        } else {
            int ca = Active(F(unsigned, E + i * 0x6c, 4), m);
            if (!ca) {
                char* P = F(char*, o, 0xc);
                fn_801BE7D0(P + (i - 1) * 0x34 + 0x28, P + i * 0x34 + 0x28, c, F(float, o, 0x18) * F(float, o, 0x178) * F(float, F(char*, o, 0x3c) + i * 0x6c, 0x68));
                P = F(char*, o, 0xc);
                fn_801BE7D0(P + (i - 1) * 0x34 + 0x28, P + i * 0x34 + 0x28, c + 8, F(float, o, 0x18) * (F(float, o, 0x178) * lbl_80380A34[0]) * F(float, F(char*, o, 0x3c) + i * 0x6c, 0x68));
                drew = 1;
            }
        }
        if (flag) {
            char* P = F(char*, o, 0xc);
            fn_801BDA74(P + (i - 1) * 0x34 + 0x28, P + i * 0x34 + 0x28, c);
            fn_801BDB48(F(char*, o, 0xc) + (i - 1) * 0x34 + 0x28, c, lbl_80380A38[0]);
            fn_801BDB48(F(char*, o, 0xc) + i * 0x34 + 0x28, c, lbl_80380A38[0]);
            drew = 1;
        }
        if (drew)
            k++;
    }
}
