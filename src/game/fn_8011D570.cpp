#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8036A8A8[]; void fn_8011D614(void*); void GridBase__Destroy(void*, int); }
extern "C" void fn_8011D570(char* p, int flags) {
    F(void*, p, 0x10) = lbl_8036A8A8;
    fn_8011D614(p);
    GridBase__Destroy(p, flags);
}
