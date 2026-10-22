inline void* operator new(unsigned, void* p) { return p; }
extern "C" int lbl_803E0350[];
struct E { char c[4]; E() {} };
struct P { int a, b; };
struct O {
    E e1[4]; E e2[4]; char pad[0x34 - 0x20]; int a; char pad2[0x30]; P t[4];
    O() {
        a = 0;
        const P* s = (P*)lbl_803E0350; int n = 4; P* d = t; do { *d++ = *s++; } while (--n);
    }
};
extern "C" void fn_802F1B10(void* o) { new (o) O; }
