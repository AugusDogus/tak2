#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034BB9C[];      // 3.39e38 (never)
int fn_80038374(char*, int, int, int);  // read next token of the given kind
}

// Read the time of the next command (kind 7: a time, kind 8: end) into +0x114.
extern "C" int fn_80038530(char* p) {
    if (!fn_80038374(p, 7, 8, -1)) return 0;
    float t;
    switch (F(int, p, 0x198)) {
    case 7:
        t = F(float, p, 0x1a4);
        break;
    case 8:
        t = lbl_8034BB9C[0];
        break;
    default:
        return 0;
    }
    F(float, p, 0x114) = t;
    return 1;
}
