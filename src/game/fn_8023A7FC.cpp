#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char CStageEntity__vtable[]; extern char CActor__vtable[]; extern int kLayerNone; extern int kLayerAll; void CActor_ctor(void* o); }
extern "C" char* fn_8023A7FC(char* o, char* s) {
    F(char*, o, 0x30) = CStageEntity__vtable;
    int zero = 0;
    char* vt2 = CActor__vtable;
    int one = 1;
    F(int, o, 0) = F(int, s, 0);
    F(int, o, 4) = F(int, s, 4);
    F(int, o, 8) = F(int, s, 8);
    int c = F(int, s, 0xc);
    F(int, o, 0x10) = zero;
    F(int, o, 0x14) = zero;
    F(int, o, 0x18) = zero;
    F(int, o, 0x1c) = zero;
    F(int, o, 0x20) = zero;
    F(int, o, 0xc) = c;
    F(int, o, 0x10) = kLayerNone;
    F(int, o, 0x14) = kLayerAll;
    F(int, o, 0x18) = kLayerNone;
    F(int, o, 0x1c) = kLayerNone;
    int t = kLayerNone;
    F(int, o, 0x24) = one;
    F(int, o, 0x20) = t;
    F(int, o, 0x28) = zero;
    F(int, o, 0x2c) = zero;
    F(char*, o, 0x30) = vt2;
    CActor_ctor(o);
    return o;
}
