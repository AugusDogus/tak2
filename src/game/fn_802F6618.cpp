#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void LevelObjectList__DestroyEntry(void*, int);
extern char lbl_8038B150[];
}
extern "C" void fn_802F6618(char* self, int pa4) {
    F(void*, self, 0x0) = lbl_8038B150;
    LevelObjectList__DestroyEntry(self, pa4);
}
