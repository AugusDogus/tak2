#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern float lbl_803D527C[]; extern float lbl_80344CB8[]; void fn_8010F194(void*, int); }
extern "C" char* fn_80003B44(char* p) {
    fn_8010F194(F(void*, p, 0x0), 0);
    char* q = p + 0xc;
    F(int, q, 0x8) = 0;
    F(float, q, 0xc) = lbl_803D527C[0] + lbl_80344CB8[0];
    return q;
}
