struct J { int* a; int* b; };
extern "C" void fn_801B7748(J* j, int v, char* base, int r6, int r7) {
    int t = ((r7 + r6) & ~7) - 0x10;
    char* p = base + t;
    int* q = (int*)(p - 0xe8);
    j->a = (int*)p;
    j->b = q;
    volatile int cr;
    asm volatile ("mfcr %0" : "=r" (cr));
    q[1] = v;
    q[2] = cr;
}
