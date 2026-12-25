#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036F350[];             // vtable
extern char lbl_8036FEC8[];             // panel vtable
extern const float lbl_80350368[];
int fn_802C9328(void*);
int CMenuItem_ctor(void*);                // page ctor
int fn_802CC79C(void*);
int fn_802CE2C4(void*);                // widget ctor
int fn_80060B00(void*);
int fn_802D04E0(void*);
int fn_8004A0D8(void*);                // memory card screen ctor
int fn_8004C8A4(void*);
int CTextItem_ctor(void*);                // text ctor
int fn_802D09EC(void*);
}

static inline void Panel(char* q) {
    fn_802CE2C4(q);
    F(char*, q, 0x198) = lbl_8036FEC8;
}

// Front-end (in-game UI) constructor.
extern "C" char* fn_80058290(char* p) {
    fn_802C9328(p);
    F(char*, p, 0x198) = lbl_8036F350;
    CMenuItem_ctor(p + 0x1ac);
    fn_802CC79C(p + 0x348);
    fn_802CE2C4(p + 0x6da4);
    Panel(p + 0x118b0);
    CMenuItem_ctor(p + 0x1c3bc);
    Panel(p + 0x1c558);
    CMenuItem_ctor(p + 0x27068);
    CMenuItem_ctor(p + 0x27204);
    CMenuItem_ctor(p + 0x273a0);
    CMenuItem_ctor(p + 0x27540);
    fn_80060B00(p + 0x276e0);
    fn_802D04E0(p + 0x2b8f8);
    fn_8004A0D8(p + 0x31ca4);
    fn_8004C8A4(p + 0x4be8c);
    fn_802CE2C4(p + 0x61f28);
    CMenuItem_ctor(p + 0x6ca34);
    CMenuItem_ctor(p + 0x6cbd0);
    CMenuItem_ctor(p + 0x6cd6c);
    CTextItem_ctor(p + 0x6cf38);
    CTextItem_ctor(p + 0x6d124);
    CTextItem_ctor(p + 0x6d310);
    CTextItem_ctor(p + 0x6d4fc);
    fn_802D09EC(p + 0x6d6e8);
    fn_802CE2C4(p + 0x757d8);
    fn_802CE2C4(p + 0x802e4);
    F(int, p, 0x6cf20) = 1;
    F(int, p, 0x6cf08) = 0;
    F(int, p, 0x757c8) = 0;
    F(float, p, 0x8adf0) = lbl_80350368[0];
    F(float, p, 0x8adf4) = lbl_80350368[0];
    F(float, p, 0x8adf8) = lbl_80350368[0];
    F(float, p, 0x8adfc) = lbl_80350368[0];
    F(int, p, 0x8ae00) = -1;
    return p;
}
