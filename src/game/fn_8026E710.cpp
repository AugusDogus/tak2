#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void BezierPath__Destroy(void*, int);
extern char lbl_80382E20[];
}
extern "C" void fn_8026E710(char* self, int pa4) {
    F(void*, self, 0x14) = lbl_80382E20;
    BezierPath__Destroy(self, pa4);
}
