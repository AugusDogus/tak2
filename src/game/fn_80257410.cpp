// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {S32 count; S32 u; S32 v; GP(S32) entries;} Surface;
int fn_80257410(Surface *p,int i){
 if(p->entries != 0) {
  if(i >= 0) {
   if(i < p->count) return p->entries[i*4];
  }
 }
 return 0;
}
}
