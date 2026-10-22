struct W { char d[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void A();
    virtual void B();
};
struct S32 { int a[8]; };
struct O {
    char pad[0x14]; int i14; char pad1[0x118 - 0x18]; int i118; unsigned char b11c; signed char b11d, b11e;
    char pad2[0x168 - 0x11f]; int* a168; int pad16c; int* a170; int n174;
};
extern "C" {
extern float lbl_803853F4[];
float fn_802D2388(void);
float fn_802D23D4(void);
void fn_8029F1D4(int);
int fn_8029F760(int, int*, int*, int*, int*);   // out a3=1 a4=1 a5=1
int fn_8029F85C(int);
int fn_8029F828(int, int);
int fn_8029F8F0(int);
}
extern "C" void fn_802D586C(W* w)
{
    O* o = (O*)w;
    if (o->i118 == 0) {
        w->B();
        return;
    }
    if (o->a170 == 0) {
        w->A();
        if (o->a170 == 0) return;
    }
    float k = lbl_803853F4[0];
    float f30 = k / fn_802D2388();
    float f31 = k / fn_802D23D4();
    fn_8029F1D4(o->i14);
    for (int i = 0; i < o->n174; i++) {
        if (!o->a168[i]) continue;
        if (!o->a170[i]) continue;
        int p8;
        int pc;
        int p10;
        int p18;
        int p1c;
        int p20;
        fn_8029F760(o->a168[i], 0, &p8, &pc, &p10);
        fn_8029F760(o->a170[i], 0, &p18, &p1c, &p20);
        *(S32*)p1c = *(S32*)pc;
        for (int j = 0; j < 4; j++) {
            float s1 = (float)o->b11d;
            float s2 = (float)o->b11e;
            float* a = (float*)p8 + j * 3;
            float* d = (float*)p18 + j * 3;
            d[0] = s1 * f30 + a[0];
            d[2] = a[2];
            d[1] = s2 * f31 + a[1];
            int c = ((unsigned char*)p10)[j * 4 + 3] * o->b11c;
            ((unsigned char*)p20)[j * 4 + 3] = c / 255;
        }
        int h2 = o->a168[i];
        int o2 = o->a170[i];
        int n = fn_8029F85C(h2);
        fn_8029F828(o2, (unsigned short)(n - 1));
        fn_8029F8F0(o->a170[i]);
    }
}
