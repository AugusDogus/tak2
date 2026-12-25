#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void WaterMesh__Destroy(void*, int);
extern char lbl_8038B440[];
}
extern "C" void fn_802E6364(char* self, int pa4) {
    F(void*, self, 0x0) = lbl_8038B440;
    WaterMesh__Destroy(self, pa4);
}
