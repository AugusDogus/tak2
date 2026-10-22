#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char* lbl_80404EDC;               // front-end state (+0xac screen)
extern F32 lbl_8034CE8C[], lbl_8034CE90[], lbl_8034CE94[], lbl_8034CE98[], lbl_8034CE9C[], lbl_8034CEA0[], lbl_8034CEA4[], lbl_8034CEA8[], lbl_8034CEAC[], lbl_8034CEB0[], lbl_8034CEB4[], lbl_8034CEB8[], lbl_8034CEBC[], lbl_8034CEC0[], lbl_8034CEC4[], lbl_8034CEC8[], lbl_8034CECC[], lbl_8034CED0[], lbl_8034CED4[], lbl_8034CED8[], lbl_8034CEDC[], lbl_8034CEE0[], lbl_8034CEE4[], lbl_8034CEE8[], lbl_8034CEEC[], lbl_8034CEF0[], lbl_8034CEF4[], lbl_8034CEF8[], lbl_8034CEFC[], lbl_8034CF00[], lbl_8034CF04[], lbl_8034CF08[], lbl_8034CF0C[];
void fn_8003E5CC(void);
char* fn_8003DB30(char*);                // current widget of the menu
int fn_8003DB9C(char*, char*);           // index of a widget
void fn_802D3EEC(char*, int);
void fn_802C7000(char*);
void fn_802C6DA8(char*, float, float);
void fn_802C722C(char*, int);
void fn_802D32EC(char*, float, float, float, float);   // colour
void fn_802D2FB0(char*, int, int, int, int);           // widget from texture id
void fn_802D3728(char*, int, float, float, float, float);
void fn_802D3EAC(char*);
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_802D3004(char*, float, float);   // position
void fn_802D31EC(char*, float);
}

#define K(n) lbl_8034##n[0]

static inline void Col(char* w, float v) { fn_802D32EC(w, v, v, v, v); }

// Panel animation state of the highlighted entry: on screens above 0 the entry's own widgets are
// reset to white; on screen 0 the panel widgets at p+0x30000 are set up for the selected entry
// (index 0..4) with its own layout.
extern "C" void fn_80042590(char* p) {
    char* menu = p + 0x10;
    fn_8003E5CC();
    char* cur = fn_8003DB30(menu);
    if (!cur) return;
    if (F(S32, lbl_80404EDC, 0xac) > 0) {
        char* A = cur + 0x524;
        if (F(S32, cur, 0x688) == 0) fn_802D3EEC(A, 0);
        char* B = cur + 0x388;
        fn_802C7000(F(GP(char), cur, 0x688));
        fn_802C6DA8(F(GP(char), cur, 0x688), K(CE8C), K(CE90));
        char* C = cur + 0x19c;
        fn_802C6DA8(F(GP(char), cur, 0x688), K(CE94), K(CE98));
        fn_802C722C(F(GP(char), cur, 0x688), 1);
        Col(A, K(CE9C));
        fn_802D2FB0(B, 0x12345678, 0, 1, 1);
        Col(B, K(CE9C));
        fn_802D3728(B, 0, K(CEA0), K(CEA4), K(CEA8), K(CEAC));
        fn_802D3728(B, 1, K(CEA0), K(CEA4), K(CEA8), K(CEAC));
        fn_802D3728(B, 2, K(CEB0), K(CEB4), K(CEB8), K(CEAC));
        fn_802D3728(B, 3, K(CEB0), K(CEB4), K(CEB8), K(CEAC));
        Col(C, K(CE9C));
        fn_802D3EAC(C);
        return;
    }
    char* base;
    switch (fn_8003DB9C(menu, cur)) {
    case 0:
    default:
        fn_802D2FB0(cur + 0x388, 8, 0, 1, 1);
        base = p + 0x30000;
        if (F(S32, base, 0x4980) == 0) fn_802D3EEC(base + 0x481c, 0);
        fn_802C7000(F(GP(char), base, 0x4980) + 0x214);
        if (F(F32, base, 0x4d3c) < K(CEBC)) fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), K(CEC0));
        else fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), K(CEC4));
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CEC8), K(CECC));
        fn_802C722C(F(GP(char), base, 0x4980) + 0x214, 0);
        fn_802D3004(base + 0x4cf0, fn_802D2388() * K(CEC8) + K(CED0), fn_802D23D4() * K(CEC8) - K(CED4));
        fn_802D31EC(base + 0x4cf0, K(CE8C));
        break;
    case 1:
        fn_802D2FB0(cur + 0x388, 8, 0, 1, 1);
        base = p + 0x30000;
        if (F(S32, base, 0x4980) == 0) fn_802D3EEC(base + 0x481c, 0);
        fn_802C7000(F(GP(char), base, 0x4980) + 0x214);
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), F(F32, base, 0x4cf0 + 0x4c));
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CEC8), K(CEC0));
        fn_802C722C(F(GP(char), base, 0x4980) + 0x214, 0);
        fn_802D31EC(base + 0x4cf0, K(CED8));
        fn_802D3004(base + 0x4cf0, fn_802D2388() * K(CEC8) + K(CEDC), fn_802D23D4() * K(CEC8) - K(CEE0));
        break;
    case 2:
        fn_802D2FB0(cur + 0x388, 6, 0, 1, 1);
        base = p + 0x30000;
        if (F(S32, base, 0x4980) == 0) fn_802D3EEC(base + 0x481c, 0);
        fn_802C7000(F(GP(char), base, 0x4980) + 0x214);
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), F(F32, base, 0x4cf0 + 0x4c));
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CEC8), K(CEE4));
        fn_802C722C(F(GP(char), base, 0x4980) + 0x214, 0);
        fn_802D31EC(base + 0x4cf0, K(CEE8));
        fn_802D3004(base + 0x4cf0, fn_802D2388() * K(CEC8) + K(CEEC), fn_802D23D4() * K(CEC8) - K(CEF0));
        break;
    case 3:
        fn_802D2FB0(cur + 0x388, 4, 0, 1, 1);
        base = p + 0x30000;
        if (F(S32, base, 0x4980) == 0) fn_802D3EEC(base + 0x481c, 0);
        fn_802C7000(F(GP(char), base, 0x4980) + 0x214);
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), F(F32, base, 0x4cf0 + 0x4c));
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CEC8), K(CEF4));
        fn_802C722C(F(GP(char), base, 0x4980) + 0x214, 0);
        fn_802D31EC(base + 0x4cf0, K(CEF8));
        fn_802D3004(base + 0x4cf0, fn_802D2388() * K(CEC8) + K(CED0), fn_802D23D4() * K(CEC8) - K(CEFC));
        break;
    case 4:
        fn_802D2FB0(cur + 0x388, 6, 0, 1, 1);
        base = p + 0x30000;
        if (F(S32, base, 0x4980) == 0) fn_802D3EEC(base + 0x481c, 0);
        fn_802C7000(F(GP(char), base, 0x4980) + 0x214);
        if (F(F32, base, 0x4d3c) < K(CEBC)) fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), K(CF00));
        else fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CE8C), K(CEF4));
        fn_802C6DA8(F(GP(char), base, 0x4980) + 0x214, K(CEC8), K(CF04));
        fn_802C722C(F(GP(char), base, 0x4980) + 0x214, 0);
        fn_802D31EC(base + 0x4cf0, K(CF08));
        fn_802D3004(base + 0x4cf0, fn_802D2388() * K(CEC8) - K(CED0), fn_802D23D4() * K(CEC8) - K(CF0C));
        break;
    }
    Col(cur + 0x19c, K(CE9C));
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=0 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0x41bd2d4e,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0x3f09186b,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=2 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0x41f78b5c,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=3 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0x4236e29e,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=4 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0xc179abbc,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=5 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0xc1a57517,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=-1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0x43960000,0x92034d88=0xc1a87d58,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=0 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0x40a00000,0x92034d88=0x4205a4e8,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=4 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x92500000,0x92034d3c=0x43960000,0x92034d88=0x422ea96e,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=0 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0xc1b80aaf,0x92100688=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1,0x92034980=0x92500000,0x92034d3c=0xc0a00000,0x92034d88=0x41f40961,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0,fn_8003DB9C=2 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x0,0x92034d3c=0x43960000,0x92034d88=0xc19441f8,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=3 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x92500000,0x92034d3c=0x40a00000,0x92034d88=0x41c3fdbe,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=4 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0xffffffff,0x92034980=0x92500000,0x92034d3c=0xc0a00000,0x92034d88=0xc210aad4,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=5 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x0,0x92034980=0x0,0x92034d3c=0xc0a00000,0x92034d88=0x41e9a9db,0x92100688=0x92600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_8003DB30=0x92100000,fn_8003DB9C=-1 PPC_POKE=0x80404EDC=0x92400000,0x924000ac=0x1,0x92034980=0x0,0x92034d3c=0x40a00000,0x92034d88=0xc04c7b10,0x92100688=0x92600000
