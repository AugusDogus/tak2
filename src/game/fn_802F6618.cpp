#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802F6408(void*, int);
extern char lbl_8038B150[];
}
extern "C" void fn_802F6618(char* self, int pa4) {
    F(void*, self, 0x0) = lbl_8038B150;
    fn_802F6408(self, pa4);
}
