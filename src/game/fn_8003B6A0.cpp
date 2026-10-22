#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034BDB4[];      // 1.3 (script version)
extern const float lbl_8034BDB8[];      // 0.0
char* fn_8003ADD8(char*);               // take a command record
int fn_80034200(char*, int, int, void*, char*, int);   // parse a command
int fn_80038374(char*, int, int, int);  // read next token of the given kind
int fn_800384C4(char*, int);            // peek a token of a kind
int fn_8003A8B8(char*, const char*);    // seek to a label
void fn_8003AE78(char*, char*);         // free a command
}

// Read the cutscene script: header (version 1.3, start time, length, flags), then each command
// (found by label), then link every command to its parent command by id.
extern "C" int fn_8003B6A0(char* p) {
    char* c = fn_8003ADD8(p);
    fn_80034200(c, F(int, p, 0xc), F(int, p, 0x10), 0, p, (F(unsigned, p, 0x4c) >> 3) & 1);
    if (F(int, c, 0x18) != 1) return 0;
    if (!fn_80038374(c, 1, -1, -1)) return 0;
    if (F(float, c, 0x1a4) != lbl_8034BDB4[0]) return 0;
    if (!fn_80038374(c, 5, -1, -1)) return 0;
    F(float, p, 0x14) = F(float, c, 0x1a4);
    if (!fn_80038374(c, 6, -1, -1)) return 0;
    F(float, p, 0x18) = F(float, c, 0x1a4);
    if (F(float, p, 0x18) <= lbl_8034BDB8[0]) return 0;
    if (fn_800384C4(c, 0x23)) {
        unsigned f = F(unsigned, c, 0x1a0);
        F(unsigned, p, 0x4c) |= f;
    }
    if (!fn_80038374(c, 2, -1, -1)) return 0;
    F(int, p, 0x60) = F(int, c, 0x1a0);
    for (int i = 0; i < F(int, p, 0x60); i++) {
        if (!fn_80038374(c, 3, -1, -1)) return 0;
        int pos = F(int, c, 0x20);
        if (!fn_8003A8B8(c, c + 0x1a8)) return 0;
        char* n = fn_8003ADD8(p);
        if (fn_80034200(n, F(int, c, 0x20), F(int, p, 0x10), F(void*, p, 0x5c), p, (F(unsigned, p, 0x4c) >> 3) & 1))
            F(char*, p, 0x5c) = n;
        else
            fn_8003AE78(p, n);
        F(int, c, 0x20) = pos;
    }
    fn_8003AE78(p, c);
    for (char* cmd = F(char*, p, 0x5c); cmd; cmd = F(char*, cmd, 0x4)) {
        int id = F(int, cmd, 0x10);
        if (id == -1) {
            F(char*, cmd, 0x14) = 0;
        } else {
            char* q;
            for (q = F(char*, p, 0x5c); q; q = F(char*, q, 0x4))
                if (F(int, q, 0xc) == id) break;
            if (q) F(char*, cmd, 0x14) = q;
        }
    }
    return 1;
}
