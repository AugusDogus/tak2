#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80405710;
extern "C" float fn_80211868(float f) { float old = lbl_80405710; lbl_80405710 = f; return old; }
