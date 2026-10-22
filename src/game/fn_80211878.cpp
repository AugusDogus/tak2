#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80405720;
extern "C" float fn_80211878(float f) { float old = lbl_80405720; lbl_80405720 = f; return old; }
