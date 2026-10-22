#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80382458[]; void fn_80264054(void*, int, int, int); }
extern "C" char* fn_80264474(char* p, int pa4, int pa5, int pa6) { fn_80264054(p, pa4, pa5, pa6); F(void*, p, 0x3c) = lbl_80382458; return p; }
