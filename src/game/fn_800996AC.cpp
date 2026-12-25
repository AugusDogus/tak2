#include "port/types.h"
extern "C" int fn_80099664(char*);
extern "C" S32 fn_802A5FA4(char*, char*);
extern "C" int AnimScript__GetPreRestoreEntryPoint(char*, int);
extern "C" int AnimScript__CallActorLabelWithResult(char*, int, int, int);
extern "C" int AnimScript__RestoreState(char*, char*, S32);
extern "C" int AnimScript__GetPostRestoreEntryPoint(char*, int);
extern "C" int fn_8009966C(char*);
extern "C" void ShatterPieces__SerializeState(char* p, char* d, int save) { if (save) { char* t = p + 0x1c; *(S32*)d = fn_802A5FA4(t, d + fn_80099664(p)); } else { char* t = p + 0x1c; int r = -2; int h = AnimScript__GetPreRestoreEntryPoint(t, 3); if (h != -1) r = AnimScript__CallActorLabelWithResult(t, h, 0, 0); if (r == -2) AnimScript__RestoreState(t, d + fn_80099664(p), *(S32*)d); h = AnimScript__GetPostRestoreEntryPoint(t, 3); if (h != -1) AnimScript__CallActorLabelWithResult(t, h, 0, 1); } fn_8009966C(p); }
