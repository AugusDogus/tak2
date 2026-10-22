#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80382538[]; void fn_80264784(void*, int, int, int); }
extern "C" char* fn_80263F70(char* p, int pa4, int pa5, int pa6) { fn_80264784(p, pa4, pa5, pa6); F(void*, p, 0x3c) = lbl_80382538; return p; }
