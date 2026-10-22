extern "C" int lbl_80405FDC;
extern "C" int fn_80238B70(int n) { int s = n; int c = lbl_80405FDC; if (c == -1) asm volatile(".long 1"); s = (s + 0x1f) & ~0x1f; int r = c; lbl_80405FDC = r + s; return r; }
