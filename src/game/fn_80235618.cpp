// ppcdiff-run: PPC_POKE=a3+0x2c=0x02000000,a3+0x38=0x01000000,a3+0x30=0x03000000
// ppcdiff-run: PPC_POKE=a3+0x2c=0x02000000,a3+0x38=0x01000000,a3+0x30=0x03000000 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a3+0x2c=0,a3+0x38=0,a3+0x30=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a3+0x2c=0x01000000,a3+0x38=0x02000000,a3+0x30=0x01000000 PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-plain: off random counts in the blob header make every loop run to the step limit; only runs with small swapped counts are meaningful
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_80236D28(char*, char*);
void fn_80237AF0(char*, int);
void fn_80232BF4(char*, char*);
void fn_802378D4(char*, char*, int);
}

static inline unsigned Rev(unsigned v) { return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }
static inline void SwI(char* p, int off) { F(unsigned, p, off) = Rev(F(unsigned, p, off)); }
static inline void SwF(char* p, int off) {   // loaded and stored as a float, like the original
    float f = F(float, p, off);
    unsigned u = Rev(*(unsigned*)&f);
    F(float, p, off) = *(float*)&u;
}

// Loader of a mesh blob written by the PC tools (little-endian): sets up the object p from blob b, byte-swapping the
// header (a word, 10 floats, 4 counts), the vertex arrays (float triples at +0x40 and after them) and the 0x24-byte face records
// in place; the arrays are then referenced from p+8 / p+0xc / p+0x14.
extern "C" void fn_80235618(char* p, int a, char* b) {
    F(int, p, 0) = a;
    F(char*, p, 4) = b;
    SwI(b, 0x0);
    SwF(b, 0x4); SwF(b, 0x8); SwF(b, 0xc);
    SwF(b, 0x10); SwF(b, 0x14); SwF(b, 0x18);
    SwF(b, 0x1c); SwF(b, 0x20); SwF(b, 0x24);
    SwF(b, 0x28);
    SwI(b, 0x30); SwI(b, 0x34); SwI(b, 0x2c); SwI(b, 0x38);
    char* hdr = F(char*, p, 4);
    F(char*, p, 8) = hdr + 0x40;
    F(char*, p, 0xc) = F(char*, p, 8) + F(int, hdr, 0x2c) * 0xc;
    F(char*, p, 0x14) = F(char*, p, 0xc) + F(int, hdr, 0x38) * 0xc;
    for (unsigned i = 0; i < F(unsigned, F(char*, p, 4), 0x2c); i++) {
        char* v = F(char*, p, 8) + i * 0xc;
        SwF(v, 0); SwF(v, 4); SwF(v, 8);
    }
    for (unsigned i = 0; i < F(unsigned, F(char*, p, 4), 0x38); i++) {
        char* v = F(char*, p, 0xc) + i * 0xc;
        SwF(v, 0); SwF(v, 4); SwF(v, 8);
    }
    F(unsigned char, p, 0x10) = fn_80236D28(F(char*, p, 8), F(char*, p, 0xc));
    for (int i = 0; i < F(int, F(char*, p, 4), 0x30); i++) {
        char* r = F(char*, p, 0x14) + i * 0x24;
        SwI(r, 0x14);
        SwI(r, 0x18);
        SwF(r, 0x8); SwF(r, 0xc); SwF(r, 0x10);
        F(unsigned short, r, 4) = (unsigned short)((F(unsigned short, r, 4) >> 8) | (F(unsigned short, r, 4) << 8));
        fn_80237AF0(r, F(unsigned char, p, 0x10));
    }
    char* faces = F(char*, p, 0x14) + F(int, F(char*, p, 4), 0x30) * 0x24;
    F(char*, p, 0x18) = faces;
    fn_80232BF4(faces, b);
    F(int, p, 0x1c) = 0;
    F(int, p, 0x24) = F(int, F(char*, p, 4), 0x30);
    F(char*, p, 0x20) = F(char*, p, 0x14);
    fn_802378D4(p + 0x28, F(char*, p, 0x14), F(int, F(char*, p, 4), 0x30));
}
