#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern void* lbl_803D6FAC[]; char* fn_802B7F54(void*); }
extern "C" short fn_8029FFA4(int i) { return F(short, fn_802B7F54(lbl_803D6FAC[0]) + i * 16, 0x6); }
