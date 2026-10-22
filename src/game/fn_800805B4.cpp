#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036A618[]; void fn_8008478C(void*); }
extern "C" char* fn_800805B4(char* p) { fn_8008478C(p); F(void*, p, 0x48) = lbl_8036A618; return p; }
