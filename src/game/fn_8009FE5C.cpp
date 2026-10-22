#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x205f656e,0x92000004=0x76616274,0x92000008=0x576f7264,0x9200000c=0x28780000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x656e7620,0x92000004=0x41622063,0x92000008=0x64000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x4c6f6e67,0x92000004=0x4e616d65,0x92000008=0x31323300
extern "C" char lbl_8035A2F4[];
extern "C" char lbl_8035A2F8[];
extern "C" int fn_80190EDC(const char*, const char*, int);
extern "C" void fn_8009FE5C(const char* s, char* out) { for (;;) { char c = *s; if (c == ' ' || c == '_') { s++; continue; } if (!fn_80190EDC(lbl_8035A2F4, s, 3) || !fn_80190EDC(lbl_8035A2F8, s, 3)) { s += 3; continue; } break; } int i = 0; char c = *s; while (c && c != ' ' && c != '(') { out[i] = c; s++; i++; if (i > 7) break; c = *s; } out[i] = 0; }
