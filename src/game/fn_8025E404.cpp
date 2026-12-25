// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float fn_8020CA60(void);
}
extern "C" float SoundDef__RandomVolume(void *arg0) {
 float r; int lo,hi; float flo,value,minimum,maximum,result;
 r=fn_8020CA60(); lo=(signed char)PORT_F(U8, arg0, 8); hi=(signed char)PORT_F(U8, arg0, 9);
 flo=(float)lo;
 value=(r*(float)(hi-lo)+flo)*0.01f;
 minimum=0.0f; maximum=1.0f;
 if(!(value>=minimum)) result=minimum;
 else if(!(value<=maximum)) result=maximum;
 else result=value;
 return result;
}
